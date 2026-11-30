// SPDX-License-Identifier: Apache-2.0
#include "PovModelInternal.hpp"
#include <QDir>
#include <QFile>
#include <QStringConverter>

namespace GmatQtPov {
double promotedComponent(const Tuple &value,size_t index)
{
   return value.size()==1 ? value.front() : index<value.size() ? value[index] : 0.0;
}
bool compareValues(const QString &operation,double left,double right)
{
   const bool equal=!povTrue(left-right);
   if (operation=="=") return equal;
   if (operation=="!=") return !equal;
   if (operation=="<=") return left<=right || equal;
   if (operation==">=") return left>=right || equal;
   return operation=="<" ? left<right : left>right;
}
QString terminatedString(QString value)
{
   const auto end=value.indexOf(QChar(u'\0'));
   if (end>=0) value.truncate(end);
   return value;
}
QString sourceLocation(const QString &file,int line)
{
   return file.isEmpty() ? QString("POV line %1").arg(line) : QString("POV %1:%2").arg(file).arg(line);
}
[[noreturn]] void sourceError(const Token &token,const QString &message)
{
   throw std::runtime_error((sourceLocation(token.file,token.line)+": "+message).toStdString());
}
Material displayMaterial()
{
   Material result; result.color=osg::Vec4(0.75f,0.75f,0.75f,1);
   result.ambient=0.2f; result.diffuse=0.8f; result.specular=0.1f; result.power=32.0f;
   return result;
}
QString arrayElementType(const SymbolValue &value)
{
   QString type=QString::number(value.index());
   if (const auto *tuple=std::get_if<Tuple>(&value)) type+=':'+QString::number(tuple->size());
   if (const auto *material=std::get_if<MaterialSymbol>(&value)) type+=':'+material->first;
   return type;
}
SymbolValue copyValue(const SymbolValue &value,const Token &origin,ImportControl &control,int depth)
{
   control.check();
   if (depth>128) sourceError(origin,"Array value nesting exceeds the model reader's limit.");
   if (const auto *array=std::get_if<Array>(&value)) {
      if (!*array) sourceError(origin,"Missing array value.");
      auto result=std::make_shared<ArrayData>();
      result->dimensions=(*array)->dimensions; result->elementType=(*array)->elementType;
      result->resizable=(*array)->resizable; result->mixed=(*array)->mixed;
      for (const auto &[index,element]:(*array)->elements) {
         control.check();
         if (const auto *value=element.get())
            result->elements.emplace(index,Binding(copyValue(*value,origin,control,depth+1)));
      }
      return result;
   }
   // Model prototypes are immutable; instances retain their own modifiers.
   return value;
}
void storeBinding(Binding &binding,const SymbolValue &value,const Token &origin,ImportControl &control)
{
   const auto type=arrayElementType(value);
   if (binding.elementArray && !binding.elementArray->mixed && binding.elementArray->elementType && *binding.elementArray->elementType!=type)
      sourceError(origin,"An array's initialized elements must have the same type.");
   auto owned=copyValue(value,origin,control);
   *binding.cell=std::move(owned);
   if (binding.elementArray && !binding.elementArray->mixed) binding.elementArray->elementType=type;
}
void storeArrayElement(const Array &array,size_t index,const SymbolValue &value,const Token &origin,ImportControl &control)
{
   Binding alias=array->elements[index]; alias.elementArray=array;
   storeBinding(alias,value,origin,control);
}
std::shared_ptr<SymbolTable> symbolOwner(std::shared_ptr<SymbolTable> scope,const QString &name)
{
   for (;scope;scope=scope->parent) if (scope->values.count(name)) return scope;
   return {};
}
bool isStringFunction(const QString &name)
{
   return name=="concat" || name=="chr" || name=="str" || name=="vstr" ||
          name=="substr" || name=="strlwr" || name=="strupr";
}
bool isVectorFunction(const QString &name)
{
   return name=="vcross" || name=="vnormalize" || name=="vrotate" || name=="vaxis_rotate";
}
bool isNumericFunction(const QString &name)
{
   static const QStringList scalarFunctions{
      "abs","acos","acosh","asin","asinh","atan","atanh","atan2",
      "ceil","cos","cosh","degrees","div","exp","floor","int","ln","log",
      "max","min","mod","pow","radians","sin","sinh","sqrt","tan","tanh",
      "vdot","vlength","defined","dimensions","dimension_size","select","strcmp","strlen"};
   return isVectorFunction(name) || scalarFunctions.contains(name);
}

SourceLexer::SourceLexer(const QString &path,const QStringList &paths,ImportControl &control) : includePaths(paths),control(control) {
   rootDirectory=QFileInfo(path).absolutePath();
   pushFile(QFileInfo(path).absoluteFilePath(),{});
}
Token SourceLexer::next() {
   if (pending) { auto result=*pending; pending.reset(); return result; }
   if (rawOnly) return raw(true);
   auto result=raw();
   while (result.text=="#" && result.kind==Token::Symbol) {
      const auto directive=raw();
      if (directive.file!=result.file || directive.kind!=Token::Word)
         sourceError(result,"Expected a directive name in the same file.");
      if (directive.text!="include") { pending=directive; return result; }
      if (frames.size()>=11) sourceError(result,"Include nesting exceeds 10 files.");
      if (!includeEvaluator) sourceError(result,"The include expression evaluator is unavailable.");
      QString filename;
      {
         // Evaluate this file's expression without expanding a following
         // directive or leaving its EOF. The expression stops on its last
         // token, so the parent has no prematurely consumed lookahead.
         QScopedValueRollback<bool> mode(rawOnly,true);
         filename=includeEvaluator(result);
      }
      if (filename.isEmpty()) sourceError(result,"#include requires a nonempty filename.");
      if (filename.contains(QChar(u'\0'))) sourceError(result,"An include filename cannot contain a NUL character.");
      const auto path=resolve(filename,result);
      pushFile(path,result);
      result=raw();
   }
   return result;
}
Token SourceLexer::peekRawToken() {
   auto saved=frames;
   try {
      auto result=raw(rawOnly); frames=std::move(saved); return result;
   } catch (...) { frames=std::move(saved); throw; }
}
bool SourceLexer::nextIsSymbol(const QString &text) {
   const auto nextToken=peekRawToken();
   return nextToken.kind==Token::Symbol && nextToken.text==text;
}
void SourceLexer::captureMacro(MacroData &macro,const Token &opening,size_t activeDepth) {
   const auto begin=frames.back().cursor;
   macro.file=frames.back().file; macro.line=frames.back().line;
   size_t nested=0;
   for (;;) {
      const auto item=raw(true);
      if (item.kind==Token::End || item.kind==Token::MacroEnd)
         sourceError(opening,"Unterminated macro definition.");
      if (item.kind!=Token::Symbol || item.text!="#") continue;
      const auto kind=raw(true);
      if (kind.kind!=Token::Word || kind.file!=item.file)
         sourceError(item,"Expected a directive name in the same file.");
      if (kind.text=="if" || kind.text=="ifdef" || kind.text=="ifndef" ||
          kind.text=="switch" || kind.text=="while" || kind.text=="for" || kind.text=="macro") {
         if (++nested+activeDepth>200) sourceError(item,"Control directive nesting exceeds 200 levels.");
      } else if (kind.text=="end") {
         if (nested) --nested;
         else { macro.text=frames.back().text.mid(begin,item.offset-begin); return; }
      }
   }
}
void SourceLexer::enterMacro(const MacroData &macro,std::shared_ptr<SymbolTable> scope) {
   Frame frame; frame.text=macro.text; frame.file=macro.file;
   frame.line=macro.line; frame.scope=std::move(scope); frame.macro=true;
   frames.clear(); frames.push_back(std::move(frame)); pending.reset();
}
Token SourceLexer::skipControl(const Token &opening,size_t activeDepth,Skip stop,size_t nested) {
   for (;;) {
      const auto item=raw(rawOnly);
      if (item.kind==Token::End || item.kind==Token::MacroEnd) sourceError(opening,"Unterminated control directive.");
      if (item.kind!=Token::Symbol || item.text!="#") continue;
      const auto kind=raw(rawOnly);
      if (kind.kind!=Token::Word || kind.file!=item.file)
         sourceError(item,"Expected a directive name in the same file.");
      if (kind.text=="if" || kind.text=="ifdef" || kind.text=="ifndef" ||
          kind.text=="switch" || kind.text=="while" || kind.text=="for" || kind.text=="macro") {
         if (++nested+activeDepth>200) sourceError(item,"Control directive nesting exceeds 200 levels.");
      } else if (kind.text=="end") {
         if (nested) --nested;
         else { pending=kind; return item; }
      } else if (!nested &&
         ((stop==Skip::Branches && (kind.text=="else" || kind.text=="elseif")) ||
          (stop==Skip::Labels && (kind.text=="else" || kind.text=="elseif" || kind.text=="case" || kind.text=="range")))) {
         pending=kind; return item;
      }
   }
}
QString SourceLexer::resolve(const QString &filename,const Token &directive) const {
      if (QDir::isAbsolutePath(filename)) return QDir::cleanPath(filename);
      QStringList directories{QFileInfo(directive.file).absolutePath(),rootDirectory};
      directories.append(includePaths); directories.removeDuplicates();
      for (const auto &directory:directories) {
         const auto candidate=QDir(directory).absoluteFilePath(filename);
         if (QFileInfo(candidate).isFile()) return candidate;
      }
      sourceError(directive,"Cannot locate include '"+filename+"'. Searched: "+directories.join(", "));
   }

void SourceLexer::pushFile(const QString &path,const Token &including) {
      QFile file(path);
      const Token origin=including.file.isEmpty() ? Token{{},1,Token::End,path} : including;
      if (!file.open(QIODevice::ReadOnly)) sourceError(origin,"Cannot open '"+path+"': "+file.errorString());
      const auto canonical=QFileInfo(file).canonicalFilePath();
      const auto identity=canonical.isEmpty() ? QFileInfo(file).absoluteFilePath() : canonical;
      for (const auto &frame:frames)
         if (frame.file==identity) sourceError(origin,"Recursive include of '"+identity+"'.");
      QByteArray encoded;
      for (;;) {
         control.check(); const auto bytes=file.read(65536);
         if (file.error()!=QFile::NoError) sourceError(origin,"Cannot read '"+path+"': "+file.errorString());
         if (bytes.isEmpty()) break;
         encoded+=bytes;
      }
      control.check();
      QStringDecoder decoder(QStringDecoder::Utf8); QString text=decoder(encoded);
      control.check();
      if (decoder.hasError()) sourceError(Token{{},1,Token::End,identity},"Source is not valid UTF-8.");
      if (text.startsWith(QChar(0xfeff))) text.remove(0,1);
      Frame frame;
      frame.text=std::move(text); frame.file=identity;
      frame.scope=including.scope ? std::make_shared<SymbolTable>(including.scope) : global;
      frames.push_back(std::move(frame));
   }

Token SourceLexer::raw(bool stopAtBoundary) {
      for (;;) {
         control.check();
         auto &frame=frames.back();
         const auto &source=frame.text; auto &cursor=frame.cursor; auto &line=frame.line;
         auto lastPoll=cursor;
         const auto scanCheck=[&] { if (cursor-lastPoll>=4096) { control.check(); lastPoll=cursor; } };
         while (cursor<source.size() && source[cursor].isSpace()) { scanCheck(); if (source[cursor]=='\n') ++line; ++cursor; }
         if (source.mid(cursor,2)=="//") {
            while (cursor<source.size() && source[cursor]!='\n') { scanCheck(); ++cursor; }
            continue;
         }
         if (source.mid(cursor,2)=="/*") {
            const Token start{{},line,Token::Symbol,frame.file,frame.scope};
            cursor+=2; int nesting=1;
            while (cursor<source.size() && nesting) {
               scanCheck();
               if (source.mid(cursor,2)=="/*") { ++nesting; cursor+=2; }
               else if (source.mid(cursor,2)=="*/") { --nesting; cursor+=2; }
               else { if (source[cursor]=='\n') ++line; ++cursor; }
            }
            if (nesting) sourceError(start,"Unterminated comment.");
            continue;
         }
         Token result{{},line,Token::End,frame.file,frame.scope};
         if (cursor>=source.size()) {
            if (frame.macro) { result.kind=Token::MacroEnd; return result; }
            if (frames.size()==1 || stopAtBoundary) return result;
            frames.pop_back(); continue;
         }
         const auto begin=cursor; const auto first=source[cursor++];
         result.offset=begin;
         if (first.isLetter() || first=='_') {
            while (cursor<source.size() && (source[cursor].isLetterOrNumber() || source[cursor]=='_')) { scanCheck(); ++cursor; }
            result.text=source.mid(begin,cursor-begin); result.kind=Token::Word;
         } else if (first.isDigit() || (first=='.' && cursor<source.size() && source[cursor].isDigit())) {
            while (cursor<source.size() && (source[cursor].isDigit() || source[cursor]=='.')) { scanCheck(); ++cursor; }
            if (cursor<source.size() && (source[cursor]=='e' || source[cursor]=='E')) {
               ++cursor;
               if (cursor<source.size() && (source[cursor]=='+' || source[cursor]=='-')) ++cursor;
               while (cursor<source.size() && source[cursor].isDigit()) { scanCheck(); ++cursor; }
            }
            result.text=source.mid(begin,cursor-begin); result.kind=Token::Number;
         } else if (first=='"') {
            bool closed=false; result.kind=Token::String;
            while (cursor<source.size()) {
               scanCheck();
               const auto character=source[cursor++];
               if (character=='"') { closed=true; break; }
               if (character=='\n') ++line;
               if (character=='\\' && cursor<source.size()) {
                  const auto escaped=source[cursor++];
                  if (escaped=='\n') ++line;
                  switch (escaped.unicode()) {
                     case 'a': result.text+=QChar(7); break;
                     case 'b': result.text+=QChar(8); break;
                     case 'f': result.text+=QChar(12); break;
                     case 'n': result.text+='\n'; break;
                     case 'r': result.text+='\r'; break;
                     case 't': result.text+='\t'; break;
                     case 'v': result.text+=QChar(11); break;
                     case 'u': {
                        if (source.size()-cursor<4) sourceError(result,"A Unicode escape needs four hexadecimal digits.");
                        unsigned code=0;
                        for (int index=0;index<4;++index) {
                           const auto digit=source[cursor++].unicode();
                           const int value=digit>='0' && digit<='9' ? digit-'0' :
                                 digit>='a' && digit<='f' ? digit-'a'+10 : digit>='A' && digit<='F' ? digit-'A'+10 : -1;
                           if (value<0) sourceError(result,"A Unicode escape needs four hexadecimal digits.");
                           code=code*16+unsigned(value);
                        }
                        result.text+=QChar(static_cast<ushort>(code)); break;
                     }
                     default: result.text+=escaped; break;
                  }
               } else result.text+=character;
            }
            if (!closed) sourceError(result,"Unterminated string.");
         } else {
            result.text=QString(first); result.kind=Token::Symbol;
            if ((first=='<' || first=='>' || first=='!') && cursor<source.size() && source[cursor]=='=')
               result.text+=source[cursor++];
         }
         return result;
      }
   }

bool isFinitePrimitive(const QString &kind)
{
   return kind=="box" || kind=="sphere" || kind=="cylinder" || kind=="cone" || kind=="torus";
}
bool isCsgObject(const QString &kind)
{
   return kind=="union" || kind=="intersection" || kind=="difference" || kind=="merge";
}

}
