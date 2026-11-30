// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "PovModel.hpp"
#include <QFileInfo>
#include <QScopedValueRollback>
#include <QString>
#include <QStringList>
#include <QThread>
#include <osg/Matrixd>
#include <osg/Vec3d>
#include <osg/Vec4>
#include <array>
#include <cmath>
#include <functional>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

namespace GmatQtPov {
class ImportCanceled final : public std::runtime_error {
public:
   ImportCanceled() : std::runtime_error("POV model import canceled.") {}
};
class ImportControl {
public:
   explicit ImportControl(const PovModelCancel &predicate) : cancel(predicate) {}
   void check() const {
      if (QThread::currentThread()->isInterruptionRequested() || (cancel && cancel())) throw ImportCanceled();
   }
private:
   const PovModelCancel &cancel;
};
using Tuple=std::vector<double>;
constexpr double PovEpsilon=1.0e-10;
inline bool povTrue(double value) { return std::abs(value)>PovEpsilon; }
double promotedComponent(const Tuple &value,size_t index);
bool compareValues(const QString &operation,double left,double right);
QString terminatedString(QString value);
struct SymbolTable;
struct Binding;
struct Token {
   QString text;
   int line=1;
   enum Kind { End,Word,Number,Symbol,String,MacroEnd } kind=End;
   QString file;
   std::shared_ptr<SymbolTable> scope;
   qsizetype offset=0;
   std::shared_ptr<Binding> reference;
   std::shared_ptr<SymbolTable> referenceOwner;
};
inline bool isComparison(const Token &token)
{
   return token.kind==Token::Symbol && (token.text=="<" || token.text=="<=" ||
      token.text=="=" || token.text=="!=" || token.text==">=" || token.text==">");
}
QString sourceLocation(const QString &file,int line);
[[noreturn]] void sourceError(const Token &token,const QString &message);

struct Material {
   std::optional<osg::Vec4> color;
   std::optional<float> ambient,diffuse,specular,power;
   void overlay(const Material &other) {
      if (other.color) color=other.color;
      if (other.ambient) ambient=other.ambient;
      if (other.diffuse) diffuse=other.diffuse;
      if (other.specular) specular=other.specular;
      if (other.power) power=other.power;
   }
};
Material displayMaterial();
struct Triangle {
   std::array<osg::Vec3d,3> vertices,normals;
   bool smooth=false;
   int line=1;
   QString file;
   Material material;
   std::shared_ptr<const std::array<Material,3>> cornerMaterials;
   std::optional<std::array<osg::Vec3d,3>> materialWeights;
};
struct Model {
   enum class Kind { Patch,Primitive,Mesh,Union,Intersection,Difference,Merge,Empty };
   osg::Matrixd matrix=osg::Matrixd::identity();
   std::vector<Triangle> faces;
   // Some primitives retain visible internal surfaces while their solid
   // membership is defined by a smaller boundary (the spindle torus union).
   std::shared_ptr<const std::vector<Triangle>> solidFaces;
   std::vector<std::shared_ptr<Model>> children;
   Material material;
   bool textureLayer=false;
   bool instance=false;
   Kind kind=Kind::Patch;
   bool closed=true,inverse=false;
   std::optional<osg::Vec3d> insideVector;
   QString file;
   int line=1;
};
using Node=std::shared_ptr<Model>;

using MaterialSymbol=std::pair<QString,Material>;
struct ArrayData;
using Array=std::shared_ptr<ArrayData>;
struct MacroData {
   struct Parameter { QString name; bool optional=false; };
   std::vector<Parameter> parameters;
   QString text,file;
   int line=1;
};
using Macro=std::shared_ptr<MacroData>;
using SymbolValue=std::variant<Tuple,Node,MaterialSymbol,osg::Matrixd,QString,Array,Macro>;
struct Binding {
   Binding() : cell(std::make_shared<std::optional<SymbolValue>>()) {}
   explicit Binding(SymbolValue value) : cell(std::make_shared<std::optional<SymbolValue>>(std::move(value))) {}
   std::shared_ptr<std::optional<SymbolValue>> cell;
   // Only formal aliases retain an element's owning array for type checks.
   // Array entries themselves have no owner link, avoiding ownership cycles.
   Array elementArray;
   const SymbolValue *get() const { return *cell ? &**cell : nullptr; }
};
struct ArrayData {
   std::vector<int> dimensions;
   std::optional<QString> elementType;
   std::map<size_t,Binding> elements;
   bool resizable=false,mixed=false;
};
QString arrayElementType(const SymbolValue &value);
SymbolValue copyValue(const SymbolValue &value,const Token &origin,ImportControl &control,int depth=0);
void storeBinding(Binding &binding,const SymbolValue &value,const Token &origin,ImportControl &control);
void storeArrayElement(const Array &array,size_t index,const SymbolValue &value,const Token &origin,ImportControl &control);
struct ArraySlot { Array array; size_t index; };
struct SymbolTable {
   explicit SymbolTable(std::shared_ptr<SymbolTable> outer={}) : parent(std::move(outer)) {}
   std::shared_ptr<SymbolTable> parent;
   std::map<QString,Binding> values;
};
std::shared_ptr<SymbolTable> symbolOwner(std::shared_ptr<SymbolTable> scope,const QString &name);
template<class T> const T *symbol(const Token &token,const QString &name)
{
   const auto owner=symbolOwner(token.scope,name);
   const auto *value=owner ? owner->values.at(name).get() : nullptr;
   return value ? std::get_if<T>(value) : nullptr;
}
bool isStringFunction(const QString &name);
bool isVectorFunction(const QString &name);
bool isNumericFunction(const QString &name);
bool isFinitePrimitive(const QString &kind);
bool isCsgObject(const QString &kind);

// Each file is a separate token stream. EOF resumes its including file without
// joining neighboring numbers/identifiers or changing their source locations.
class SourceLexer {
   struct Frame {
      QString text,file;
      qsizetype cursor=0;
      int line=1;
      std::shared_ptr<SymbolTable> scope;
      bool macro=false;
   };
public:
   struct Bookmark { std::vector<Frame> frames; std::optional<Token> pending; };
   enum class Skip { Branches,Labels,End };
   SourceLexer(const QString &path,const QStringList &paths,ImportControl &control);
   const std::shared_ptr<SymbolTable> &globals() const { return global; }
   void setIncludeEvaluator(std::function<QString(const Token &)> evaluator) { includeEvaluator=std::move(evaluator); }
   Token next();
   Token peekRawToken();
   bool nextIsSymbol(const QString &text);
   Bookmark bookmark() const { return {frames,pending}; }
   void restore(const Bookmark &state) { frames=state.frames; pending=state.pending; }
   bool atSource(const Token &origin) const { return frames.back().file==origin.file && frames.back().scope==origin.scope; }
   void captureMacro(MacroData &macro,const Token &opening,size_t activeDepth);
   void enterMacro(const MacroData &macro,std::shared_ptr<SymbolTable> scope);
   Token skipControl(const Token &opening,size_t activeDepth,Skip stop=Skip::Branches,size_t nested=0);
private:
   std::vector<Frame> frames;
   QString rootDirectory;
   QStringList includePaths;
   std::optional<Token> pending;
   std::shared_ptr<SymbolTable> global=std::make_shared<SymbolTable>();
   std::function<QString(const Token &)> includeEvaluator;
   bool rawOnly=false;
   ImportControl &control;

   QString resolve(const QString &filename,const Token &directive) const;
   void pushFile(const QString &path,const Token &including);
   Token raw(bool stopAtBoundary=false);
};

class Parser {
public:
   Parser(const QString &path,const QStringList &includePaths,ImportControl &control) : lexer(path,includePaths,control),control(control) {
      auto &values=lexer.globals()->values;
      values["pi"]=Binding(Tuple{3.14159265358979323846});
      values["x"]=Binding(Tuple{1,0,0}); values["y"]=Binding(Tuple{0,1,0}); values["z"]=Binding(Tuple{0,0,1});
      values["t"]=Binding(Tuple{0,0,0,1}); values["u"]=Binding(Tuple{1,0}); values["v"]=Binding(Tuple{0,1});
      values["on"]=Binding(Tuple{1}); values["off"]=Binding(Tuple{0}); values["true"]=Binding(Tuple{1}); values["false"]=Binding(Tuple{0});
      values["yes"]=Binding(Tuple{1}); values["no"]=Binding(Tuple{0});
      lexer.setIncludeEvaluator([this](const Token &origin) { return includeFilename(origin); });
      next();
   }
   Node parse();
private:
   SourceLexer lexer;
   ImportControl &control;
   int depth=0;
   bool rawIdentifier=false;
   size_t macroBoundaryFloor=0;
   enum class ControlKind { If,For,While,Switch,Macro };
   struct Control {
      Token opening;
      quint64 identity=0;
      bool taken=false,elseSeen=false;
      bool labelSeen=false;
      ControlKind kind=ControlKind::If;
      std::optional<SourceLexer::Bookmark> bookmark;
      Token replay;
      std::shared_ptr<SymbolTable> counterScope;
      QString counter;
      double bound=0,step=1;
      double selection=0;
   };
   std::vector<Control> controls;
   quint64 controlIdentity=0;
   Token token;
   [[noreturn]] void fail(const QString &message) const {
      sourceError(token,message);
   }
   void next();
   void expandToken();
   void defineMacro(const Token &origin);
   void invokeMacro();
   std::optional<Binding> macroArgument(bool optional,const std::shared_ptr<SymbolTable> &callerScope);
   void returnMacro();
   void expandArrayReference();
   ArraySlot arrayReference(bool allowMissing);
   std::optional<SymbolValue> identifierValue(bool allowMissing);
   int arrayInteger(double value,const Token &origin);
   Array arrayDeclaration();
   void arrayInitializer(const Array &array,size_t dimension,size_t base);
   SymbolValue declarationValue(bool &leftEnd);
   void prepareDirectives();
   bool take(const QString &text) { prepareDirectives(); if (token.kind==Token::String || token.text!=text) return false; next(); return true; }
   bool closeBlock(bool leaveEnd) {
      prepareDirectives();
      if (token.kind!=Token::Symbol || token.text!="}") return false;
      if (!leaveEnd) next();
      return true;
   }
   void expect(const QString &text) { if (!take(text)) fail("Expected '"+text+"', found '"+token.text+"'."); }
   QString word() { prepareDirectives(); if (token.kind!=Token::Word) fail("Expected an identifier."); const auto value=token.text; next(); return value; }
   Tuple value();
   Tuple expression();
   Tuple logical();
   Tuple relation();
   Tuple product();
   Tuple atom();
   Tuple primary();
   Tuple numericFunction();
   Tuple combine(const Tuple &left,const Tuple &right,QChar operation);
   Tuple vectorValue(size_t dimensions) {
      auto result=value();
      if (result.size()==1) result.resize(dimensions,result.front());
      else if (result.size()<dimensions) result.resize(dimensions,0.0);
      if (result.size()!=dimensions) fail("Too many vector components for this field.");
      return result;
   }
   double scalar() { const auto result=value(); if (result.size()!=1) fail("Expected a scalar."); return result[0]; }
   int count() {
      const double result=scalar();
      if (result<0 || result!=std::floor(result) || result>std::numeric_limits<int>::max())
         fail("Invalid list count.");
      return static_cast<int>(result);
   }
   osg::Vec3d vector() {
      const auto result=vectorValue(3);
      return {result[0],result[1],result[2]};
   }
   Tuple colorValue();
   QString stringValue(bool leaveEnd=false);
   bool startsString() const { return token.kind==Token::String || (token.kind==Token::Word && (isStringFunction(token.text) || symbol<QString>(token,token.text))); }
   QString includeFilename(const Token &origin);
   int stringInteger();
   QString numberString(double value,int width,int precision);
   Material materialBlock(const QString &kind,bool leaveEnd=false);
   Node object(bool leaveEnd=false,bool meshTriangle=false);
   Node primitive(bool leaveEnd=false);
   Node mesh2(bool leaveEnd=false);
   bool modifier(Model &model);
   osg::Matrixd transformBlock(bool leaveEnd=false);
   void transform(Model &model,const QString &kind,bool leaveEnd=false);
   void directive();
   bool conditionalPredicate(const QString &kind,bool repeatedWhile=false);
   void conditional(const QString &kind,const Token &origin);
   void validateControlContext(size_t count,const std::optional<Control> &owner,const Token &origin);
   void loop(const QString &kind,const Token &origin);
   void finishLoop(const Token &origin);
   void breakControl(const Token &origin);
   double loopCounter(const Control &loop) const;
   void switchBlock(const Token &origin);
   void switchLabel(const QString &kind,const Token &origin);
   void switchDefault(const Token &origin);
   void nextDirectiveToken();
   void skipRenderBlock();
};

}
