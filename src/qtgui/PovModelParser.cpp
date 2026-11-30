// SPDX-License-Identifier: Apache-2.0
#include "PovModelInternal.hpp"
#include <algorithm>
#include <iomanip>
#include <locale>
#include <sstream>

namespace GmatQtPov {
void Parser::next()
{
   for (;;) {
      token=lexer.next();
      if (token.kind!=Token::MacroEnd) break;
      returnMacro();
   }
   if (!rawIdentifier) {
      // A final emitted token retains its own scope, while its following
      // delimiter belongs to the caller. Directive keywords remain pending
      // until directive() has read them under rawIdentifier mode.
      if (!(token.kind==Token::Symbol && token.text=="#"))
         while (controls.size()>macroBoundaryFloor && lexer.peekRawToken().kind==Token::MacroEnd) returnMacro();
      expandToken();
   }
}

void Parser::expandToken()
{
   if (token.kind==Token::Word && symbol<Macro>(token,token.text)) invokeMacro();
   else expandArrayReference();
}

void Parser::defineMacro(const Token &origin)
{
   if (controls.size()>=200) sourceError(origin,"Control directive nesting exceeds 200 levels.");
   auto macro=std::make_shared<MacroData>();
   {
      QScopedValueRollback<bool> raw(rawIdentifier,true);
      next();
      if (token.kind!=Token::Word) fail("Expected a macro name.");
      const auto name=token.text;
      if (const auto owner=symbolOwner(token.scope,name))
         if (owner->values.at(name).get() && !symbol<Macro>(token,name))
            fail("A macro cannot replace a non-macro identifier without #undef.");
      next();
      if (token.kind!=Token::Symbol || token.text!="(") fail("Expected '(' after a macro name.");
      next();
      while (!(token.kind==Token::Symbol && token.text==")")) {
         MacroData::Parameter parameter;
         if (token.kind==Token::Word && token.text=="optional") { parameter.optional=true; next(); }
         if (token.kind!=Token::Word) fail("Expected a macro parameter name.");
         parameter.name=token.text;
         if (std::any_of(macro->parameters.begin(),macro->parameters.end(),[&](const auto &p) { return p.name==parameter.name; }))
            fail("Duplicate macro parameter name.");
         macro->parameters.push_back(std::move(parameter)); next();
         if (token.kind==Token::Symbol && token.text==",") next();
         else if (token.kind!=Token::Symbol || token.text!=")") fail("Expected ',' or ')' in a macro header.");
      }
      lexer.captureMacro(*macro,origin,controls.size()+1);
      // Definitions retain text and parameter names, never their defining
      // scope. They are global, including definitions made by another macro.
      lexer.globals()->values[name]=Binding(macro);
   }
   nextDirectiveToken();
}

std::optional<Binding> Parser::macroArgument(bool optional,const std::shared_ptr<SymbolTable> &callerScope)
{
   prepareDirectives();
   const Token origin=token;
   const auto delimiter=[](const Token &item) { return item.kind==Token::Symbol && (item.text=="," || item.text==")"); };
   if (delimiter(token)) {
      if (!optional) sourceError(origin,"A required macro argument cannot be omitted.");
      return {};
   }
   if (token.kind==Token::Word && !symbol<Macro>(token,token.text)) {
      std::optional<Binding> actual;
      std::optional<ArraySlot> slot;
      auto actualOwner=origin.reference ? origin.referenceOwner : symbolOwner(origin.scope,origin.text);
      if (token.reference && !lexer.nextIsSymbol("[")) {
         actual=*token.reference; actualOwner=token.referenceOwner;
      } else if (lexer.nextIsSymbol("[")) {
         slot=arrayReference(true);
         actual=slot->array->elements[slot->index];
         actual->elementArray=slot->array;
      } else if (const auto owner=symbolOwner(origin.scope,origin.text)) actual=owner->values.at(origin.text);
      if (delimiter(lexer.peekRawToken())) {
         if (!actual || !actual->get()) {
            if (!optional) sourceError(origin,"A required macro argument must be initialized.");
            actual.reset();
         } else {
            bool callerOwned=false;
            for (auto scope=callerScope;scope;scope=scope->parent)
               if (scope==actualOwner) { callerOwned=true; break; }
            // A value emitted from a nested macro's local table cannot be a
            // reference into that shorter-lived invocation. Native parsing
            // likewise compares its table context with the calling context.
            if (!callerOwned) actual=Binding(copyValue(*actual->get(),origin,control));
         }
         QScopedValueRollback<bool> raw(rawIdentifier,true); next();
         return actual;
      }
      if (slot) {
         if (!actual->get()) sourceError(origin,"Reference to an uninitialized array element.");
         // Subscripts have already been evaluated once. Preserve that typed
         // read while parsing the rest of a by-value expression.
         auto view=std::make_shared<SymbolTable>(origin.scope);
         view->values.emplace(origin.text,Binding(*actual->get()));
         token=origin; token.scope=std::move(view);
      }
   }
   bool leftEnd=false; const auto value=declarationValue(leftEnd);
   Binding owned(copyValue(value,origin,control));
   if (leftEnd) { QScopedValueRollback<bool> raw(rawIdentifier,true); next(); }
   return owned;
}

void Parser::invokeMacro()
{
   const Token origin=token; const Macro macro=*symbol<Macro>(token,token.text);
   if (!macro) sourceError(origin,"Missing macro definition.");
   if (controls.size()>=200) sourceError(origin,"Control directive nesting exceeds 200 levels.");
   const auto count=controls.size();
   const std::optional<Control> owner=controls.empty() ? std::nullopt : std::optional<Control>(controls.back());
   std::vector<std::optional<Binding>> arguments;
   {
      // The caller's final ')' still belongs to this invocation header.
      // Only macros expanded while reading its arguments may retire here.
      QScopedValueRollback<size_t> boundary(macroBoundaryFloor,count);
      {
         QScopedValueRollback<bool> raw(rawIdentifier,true); next();
         if (token.kind!=Token::Symbol || token.text!="(") fail("Expected '(' after a macro name.");
         next();
      }
      for (size_t index=0;index<macro->parameters.size();++index) {
         if (index+1<macro->parameters.size() && token.kind==Token::Symbol && token.text==")")
            fail("The macro argument list ended before its final parameter.");
         arguments.push_back(macroArgument(macro->parameters[index].optional,origin.scope));
         if (token.kind==Token::Symbol && token.text==",") {
            QScopedValueRollback<bool> raw(rawIdentifier,true); next();
         } else if (index+1<macro->parameters.size()) fail("Expected ',' between macro arguments.");
      }
      if (token.kind!=Token::Symbol || token.text!=")") fail("Unexpected or excess macro arguments; expected ')'.");
   }
   validateControlContext(count,owner,origin);
   if (controls.size()>=200) sourceError(origin,"Control directive nesting exceeds 200 levels.");
   if (controlIdentity==std::numeric_limits<quint64>::max()) sourceError(origin,"Control identity capacity exceeded.");
   auto scope=std::make_shared<SymbolTable>(origin.scope);
   // All arguments are evaluated in the caller before formal bindings exist.
   // Missing optional arguments add no entry, matching native outer lookup.
   for (size_t index=0;index<arguments.size();++index)
      if (arguments[index]) scope->values.emplace(macro->parameters[index].name,*arguments[index]);
   Control frame; frame.kind=ControlKind::Macro; frame.opening=origin;
   frame.identity=++controlIdentity; frame.bookmark=lexer.bookmark();
   controls.push_back(std::move(frame));
   lexer.enterMacro(*macro,std::move(scope)); next();
}

void Parser::returnMacro()
{
   if (controls.empty() || controls.back().kind!=ControlKind::Macro || !controls.back().bookmark)
      fail("A macro ended with an unclosed control directive.");
   lexer.restore(*controls.back().bookmark); controls.pop_back();
}

int Parser::arrayInteger(double value,const Token &origin)
{
   // POV array dimensions/subscripts use integer conversion with its small
   // boundary allowance, rather than the mesh count/index integer policy.
   const double truncated=std::trunc(value+PovEpsilon);
   if (!std::isfinite(value) || value < -PovEpsilon || truncated<0 ||
       truncated>std::numeric_limits<int>::max())
      sourceError(origin,"Invalid array dimension or subscript.");
   return static_cast<int>(truncated);
}

ArraySlot Parser::arrayReference(bool allowMissing)
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Array reference nesting exceeds the model reader's limit.");
   const Token origin=token;
   const auto *named=symbol<Array>(origin,origin.text);
   if (!named || !*named) sourceError(origin,"Indexed identifier is not an array.");
   Array array=*named;
   for (;;) {
      size_t index=0;
      next();
      for (size_t dimension=0;dimension<array->dimensions.size();++dimension) {
         expect("["); const Token subscript=token;
         const int coordinate=arrayInteger(scalar(),subscript);
         if (token.kind!=Token::Symbol || token.text!="]") fail("Expected ']' after an array subscript.");
         if (coordinate>=array->dimensions[dimension]) {
            if (!array->resizable) sourceError(subscript,"Array subscript is out of range.");
            if (coordinate==std::numeric_limits<int>::max()) sourceError(subscript,"Dynamic array size exceeds the dimension limit.");
            // Native dynamic arrays grow on every access, including defined,
            // undef and an uninitialized read which subsequently fails.
            array->dimensions[0]=coordinate+1;
         }
         index=index*static_cast<size_t>(array->dimensions[dimension])+static_cast<size_t>(coordinate);
         if (dimension+1<array->dimensions.size()) next();
      }
      const auto element=array->elements.find(index);
      if (!lexer.nextIsSymbol("[")) {
         if (!allowMissing && (element==array->elements.end() || !element->second.get()))
            sourceError(origin,"Reference to an uninitialized array element.");
         return {array,index};
      }
      if (element==array->elements.end() || !element->second.get()) sourceError(origin,"Reference to an uninitialized nested array.");
      const auto *child=std::get_if<Array>(element->second.get());
      if (!child || !*child) sourceError(origin,"Extra subscripts require a nested array element.");
      array=*child;
   }
}

void Parser::expandArrayReference()
{
   if (token.kind!=Token::Word || !symbol<Array>(token,token.text) || !lexer.nextIsSymbol("[")) return;
   const Token origin=token;
   const auto slot=arrayReference(false);
   // A resolved read is one typed token for all existing value consumers.
   // Its closing ']' is already read, but the next token/include is untouched.
   auto view=std::make_shared<SymbolTable>(origin.scope);
   view->values.emplace(origin.text,Binding(*slot.array->elements.at(slot.index).get()));
   token=origin; token.scope=std::move(view);
   auto alias=slot.array->elements.at(slot.index); alias.elementArray=slot.array;
   token.reference=std::make_shared<Binding>(std::move(alias));
   token.referenceOwner=origin.reference ? origin.referenceOwner : symbolOwner(origin.scope,origin.text);
}

std::optional<SymbolValue> Parser::identifierValue(bool allowMissing)
{
   if (token.kind!=Token::Word) fail("Expected an identifier.");
   const Token origin=token;
   std::optional<SymbolValue> result;
   if (lexer.nextIsSymbol("[")) {
      const auto slot=arrayReference(allowMissing);
      const auto found=slot.array->elements.find(slot.index);
      if (found!=slot.array->elements.end() && found->second.get()) result=*found->second.get();
   } else if (const auto owner=symbolOwner(origin.scope,origin.text)) {
      if (const auto *value=owner->values.at(origin.text).get()) result=*value;
   }
   if (!result && !allowMissing) sourceError(origin,"Undefined identifier '"+origin.text+"'.");
   return result;
}

Array Parser::arrayDeclaration()
{
   const Token origin=token;
   auto array=std::make_shared<ArrayData>();
   // Retain the final declaration token until its value has been committed.
   // Raw structural lookahead cannot execute the next include or directive.
   const auto next=lexer.peekRawToken();
   if (next.kind==Token::Word && next.text=="mixed") { this->next(); array->mixed=true; }
   size_t total=1;
   while (lexer.nextIsSymbol("[")) {
      this->next();
      if (array->dimensions.size()==5) sourceError(origin,"An array can have at most five dimensions.");
      expect("["); const int size=arrayInteger(scalar(),origin);
      if (size==0 || total>std::numeric_limits<size_t>::max()/static_cast<size_t>(size))
         sourceError(origin,"Invalid or excessive array dimensions.");
      total*=static_cast<size_t>(size); array->dimensions.push_back(size);
      if (token.kind!=Token::Symbol || token.text!="]") fail("Expected ']' after an array dimension.");
   }
   if (array->dimensions.empty()) { array->dimensions.push_back(0); array->resizable=true; }
   const auto initializer=lexer.peekRawToken();
   if ((initializer.kind==Token::Symbol && initializer.text=="{") ||
       (initializer.kind==Token::Word && initializer.text=="optional")) {
      this->next(); arrayInitializer(array,0,0);
   }
   return array;
}

void Parser::arrayInitializer(const Array &array,size_t dimension,size_t base)
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Array initializer nesting exceeds the model reader's limit.");
   const bool optional=take("optional");
   expect("{");
   if (dimension+1<array->dimensions.size()) {
      const auto size=static_cast<size_t>(array->dimensions[dimension]);
      for (size_t index=0;index<size;++index) {
         control.check();
         arrayInitializer(array,dimension+1,base*size+index); next();
         // Native comma parsing is optional between complete row values.
         take(",");
      }
   } else {
      const auto size=static_cast<size_t>(array->dimensions[dimension]);
      bool properlyDelimited=true;
      for (size_t index=0;array->resizable || index<size;++index) {
         control.check(); prepareDirectives();
         const bool closing=token.kind==Token::Symbol && token.text=="}";
         if (array->resizable) {
            if (closing) {
               // The native parser reserves and then removes one end probe;
               // a sparse array can set the resulting size directly.
               array->dimensions[0]=static_cast<int>(index); break;
            }
            if (index>=static_cast<size_t>(std::numeric_limits<int>::max()))
               fail("Dynamic array size exceeds the dimension limit.");
            array->dimensions[0]=static_cast<int>(index+1);
         }
         const bool empty=closing || (token.kind==Token::Symbol && token.text==",");
         if (closing && (index+1!=size || !properlyDelimited))
            fail("The array initializer ended before its final position.");
         const Token origin=token;
         bool missing=empty;
         if (!missing && optional && token.kind==Token::Word && !lexer.nextIsSymbol("[")) {
            const auto owner=symbolOwner(token.scope,token.text);
            const auto following=lexer.peekRawToken();
            // Optional omission accepts an undeclared plain identifier.
            // Uninitialized indexed values still use normal read errors.
            if ((!owner || !owner->values.at(token.text).get()) &&
                following.kind==Token::Symbol && (following.text=="," || following.text=="}")) {
               missing=true; next();
            }
         }
         if (missing) {
            if (!optional) sourceError(origin,"An ordinary array initializer requires every value.");
         } else {
            bool leftEnd=false; const auto value=declarationValue(leftEnd);
            storeArrayElement(array,base*size+index,value,origin,control);
            if (leftEnd) next();
         }
         properlyDelimited=take(",");
      }
   }
   // A final comma can precede the end of a generating control/macro. Finish
   // those already active directives before checking the enclosing brace.
   prepareDirectives();
   if (token.kind!=Token::Symbol || token.text!="}") fail("Array initializer does not match its dimensions.");
}

void Parser::prepareDirectives()
{
   for (;;) {
      if (!rawIdentifier && token.kind==Token::Word && symbol<Macro>(token,token.text)) invokeMacro();
      else if (token.kind==Token::Symbol && token.text=="#") directive();
      else return;
   }
}

QString Parser::includeFilename(const Token &origin)
{
   QScopedValueRollback<Token> saved(token);
   QScopedValueRollback<size_t> boundary(macroBoundaryFloor,controls.size());
   next();
   const auto filename=stringValue(true);
   if (!lexer.atSource(origin))
      sourceError(origin,"The include filename expression must finish in its including source context.");
   return filename;
}

int Parser::stringInteger()
{
   const double result=std::trunc(scalar());
   if (result<std::numeric_limits<int>::min() || result>std::numeric_limits<int>::max())
      fail("String-function integer argument exceeds its supported range.");
   return static_cast<int>(result);
}

QString Parser::numberString(double value,int width,int precision)
{
   if (!std::isfinite(value)) fail("Cannot format a nonfinite number.");
   std::ostringstream output; output.imbue(std::locale::classic());
   output<<std::fixed<<std::setprecision(precision<0 ? 6 : precision);
   if (width<0) output<<std::internal<<std::setfill('0');
   const auto length=width<0 ? -static_cast<long long>(width) : static_cast<long long>(width);
   output.width(static_cast<std::streamsize>(length)); output<<value;
   if (!output) fail("Unable to format a number as a string.");
   return QString::fromStdString(output.str());
}

QString Parser::stringValue(bool leaveEnd)
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Nesting exceeds the static model reader's limit.");
   prepareDirectives();
   if (token.kind==Token::String) {
      const auto result=token.text; if (!leaveEnd) next(); return result;
   }
   if (token.kind!=Token::Word) fail("Expected a string expression.");
   if (const auto *declared=symbol<QString>(token,token.text)) {
      const auto result=*declared; if (!leaveEnd) next(); return result;
   }
   const auto function=word();
   if (!isStringFunction(function)) fail("Unsupported or undefined string identifier '"+function+"'.");
   expect("("); QString result;
   if (function=="concat") {
      result=stringValue(); expect(","); result+=stringValue();
      while (take(",")) result+=stringValue();
   } else if (function=="strlwr" || function=="strupr") {
      const auto input=stringValue();
      result=function=="strlwr" ? input.toLower() : input.toUpper();
   } else if (function=="substr") {
      const auto input=stringValue(); expect(",");
      const int start=stringInteger(); expect(","); const int length=stringInteger();
      if (start<1 || length<0 || qsizetype(start-1)>input.size() || qsizetype(length)>input.size()-qsizetype(start-1))
         fail("Substring position/length exceeds its source string.");
      result=input.mid(start-1,length);
   } else if (function=="chr") {
      const int code=stringInteger();
      if (code<0 || code>65535) fail("chr requires a character code from 0 to 65535 in the UTF-8 model reader.");
      result=QString(QChar(static_cast<ushort>(code)));
   } else if (function=="str") {
      const double number=scalar(); expect(","); const int width=stringInteger(); expect(",");
      const int precision=stringInteger(); result=numberString(number,width,precision);
   } else {
      const int components=std::clamp(stringInteger(),2,5); expect(",");
      const auto values=vectorValue(static_cast<size_t>(components)); expect(",");
      const auto separator=stringValue(); expect(","); const int width=stringInteger(); expect(",");
      const int precision=stringInteger();
      for (int index=0;index<components;++index) {
         if (index) result+=separator;
         result+=numberString(values[index],width,precision);
      }
   }
   if (token.kind!=Token::Symbol || token.text!=")") fail("Expected ')' after string-function arguments.");
   if (!leaveEnd) next();
   return result;
}

Tuple Parser::combine(const Tuple &left,const Tuple &right,QChar operation)
{
   const auto size=std::max(left.size(),right.size());
   Tuple result(size);
   for (size_t i=0;i<size;++i) {
      // POV scalar operands repeat in every component. Shorter vectors grow
      // with zero components instead of repeating their last component.
      const double a=left.size()==1 ? left[0] : i<left.size() ? left[i] : 0.0;
      const double b=right.size()==1 ? right[0] : i<right.size() ? right[i] : 0.0;
      if (operation=='/' && b==0.0) fail("Division by zero.");
      result[i]=operation=='+' ? a+b : operation=='-' ? a-b : operation=='*' ? a*b : a/b;
      if (!std::isfinite(result[i])) fail("Nonfinite expression result.");
   }
   return result;
}
Tuple Parser::value()
{
   auto result=product();
   for (;;) {
      prepareDirectives();
      if (token.text!="+" && token.text!="-") break;
      const auto op=token.text[0]; next(); result=combine(result,product(),op);
   }
   return result;
}
Tuple Parser::expression()
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Expression nesting exceeds the model reader's limit.");
   auto result=logical();
   if (take("?")) {
      if (result.size()!=1) fail("A conditional predicate must be a scalar.");
      const bool selected=povTrue(result.front());
      // Native scene parsing evaluates both arms, then retains the selected
      // value and its actual width. Preserve errors in either arm as well.
      auto yes=expression(); expect(":"); auto no=expression();
      result=selected ? std::move(yes) : std::move(no);
   }
   return result;
}
Tuple Parser::logical()
{
   auto result=relation();
   for (;;) {
      prepareDirectives();
      if (token.kind!=Token::Symbol || (token.text!="&" && token.text!="|")) break;
      const auto operation=token.text; next(); const auto right=relation();
      const size_t width=std::max(result.size(),right.size()); Tuple combined(width);
      for (size_t index=0;index<width;++index) {
         const bool a=povTrue(promotedComponent(result,index));
         const bool b=povTrue(promotedComponent(right,index));
         combined[index]=operation=="&" ? a && b : a || b;
      }
      result=std::move(combined);
   }
   return result;
}
Tuple Parser::relation()
{
   prepareDirectives();
   if (startsString()) {
      const auto left=terminatedString(stringValue());
      if (!isComparison(token)) fail("Expected a string comparison operator.");
      const auto operation=token.text; next();
      const auto right=terminatedString(stringValue());
      const int order=QString::compare(left,right,Qt::CaseSensitive);
      return {compareValues(operation,order,0) ? 1.0 : 0.0};
   }
   auto result=value();
   while (isComparison(token)) {
      const auto operation=token.text; next(); const auto right=value();
      const size_t width=std::max(result.size(),right.size()); Tuple compared(width);
      for (size_t index=0;index<width;++index)
         compared[index]=compareValues(operation,promotedComponent(result,index),promotedComponent(right,index));
      result=std::move(compared);
   }
   return result;
}
Tuple Parser::product()
{
   auto result=atom();
   for (;;) {
      prepareDirectives();
      if (token.text!="*" && token.text!="/") break;
      const auto op=token.text[0]; next(); result=combine(result,atom(),op);
   }
   return result;
}
Tuple Parser::atom()
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Nesting exceeds the static mesh reader's limit.");
   prepareDirectives();
   if (take("+")) return atom();
   if (take("-")) { auto result=atom(); for (auto &number:result) number=-number; return result; }
   if (take("!")) { auto result=atom(); for (auto &number:result) number=povTrue(number) ? 0.0 : 1.0; return result; }
   auto result=primary();
   while (take(".")) {
      const Token origin=token;
      const auto component=word();
      int index=-1;
      if (component=="x" || component=="u" || component=="red") index=0;
      else if (component=="y" || component=="v" || component=="green") index=1;
      else if (component=="z" || component=="blue") index=2;
      else if (component=="t" || component=="filter") index=3;
      else if (component=="transmit") index=4;
      if (index<0) sourceError(origin,"Unsupported vector/color component '"+component+"'.");
      // Use the same scalar broadcast and shorter-vector zero extension as
      // other numeric vector operands before extracting a component.
      const double selected=result.size()==1 ? result.front() :
         static_cast<size_t>(index)<result.size() ? result[index] : 0.0;
      result={selected};
   }
   return result;
}

Tuple Parser::primary()
{
   if (take("(")) { auto result=expression(); expect(")"); return result; }
   if (take("<")) {
      Tuple result;
      do { result.push_back(scalar()); if (result.size()>5) fail("Too many vector components."); } while (take(","));
      expect(">"); return result;
   }
   if (token.kind==Token::Number) {
      bool valid=false; const auto number=token.text.toDouble(&valid);
      if (!valid || !std::isfinite(number)) fail("Invalid finite number.");
      next(); return {number};
   }
   if (token.kind==Token::Word) {
      if (isNumericFunction(token.text)) return numericFunction();
      const auto *found=symbol<Tuple>(token,token.text);
      if (!found) fail("Unsupported or undefined numeric identifier '"+token.text+"'.");
      auto result=*found; next(); return result;
   }
   fail("Expected a static number or vector.");
}

Tuple Parser::numericFunction()
{
   const Token origin=token;
   const auto function=word();
   if (function=="defined" || function=="dimensions" || function=="dimension_size") {
      {
         // defined must be able to inspect an uninitialized array element.
         // Read its root as an identifier before ordinary typed expansion.
         QScopedValueRollback<bool> raw(rawIdentifier,true);
         expect("(");
      }
      const auto identifier=identifierValue(function=="defined");
      next();
      double result=identifier ? 1.0 : 0.0;
      if (function!="defined") {
         const auto *array=identifier ? std::get_if<Array>(&*identifier) : nullptr;
         if (!array || !*array) sourceError(origin,function+" requires an array identifier.");
         result=static_cast<double>((*array)->dimensions.size());
         if (function=="dimension_size") {
            expect(","); const int dimension=arrayInteger(scalar(),origin);
            if (dimension<1 || static_cast<size_t>(dimension)>(*array)->dimensions.size())
               sourceError(origin,"Array dimensions are numbered from one through the array's rank.");
            result=(*array)->dimensions[dimension-1];
         }
      }
      expect(")"); return {result};
   }
   expect("(");
   if (function=="strcmp" || function=="strlen") {
      const auto left=terminatedString(stringValue()); double result=left.size();
      if (function=="strcmp") {
         expect(","); const auto right=terminatedString(stringValue());
         result=QString::compare(left,right,Qt::CaseSensitive);
      }
      expect(")"); return {result};
   }
   std::vector<Tuple> arguments;
   if (!take(")")) {
      do { arguments.push_back(value()); } while (take(","));
      expect(")");
   }
   const auto arity=[&](size_t count) {
      if (arguments.size()!=count)
         sourceError(origin,function+" requires "+QString::number(count)+" arguments.");
   };
   const auto number=[&](size_t index) {
      if (arguments[index].size()!=1)
         sourceError(origin,function+" requires scalar arguments.");
      return arguments[index].front();
   };
   const auto vectorArgument=[&](size_t index) {
      const auto &tuple=arguments[index];
      if (tuple.size()>3)
         sourceError(origin,function+" requires three-component vectors.");
      osg::Vec3d result;
      for (size_t axis=0;axis<3;++axis)
         result[axis]=tuple.size()==1 ? tuple.front() : axis<tuple.size() ? tuple[axis] : 0.0;
      return result;
   };
   const auto unit=[&](osg::Vec3d vector) {
      const double scale=std::max({std::abs(vector.x()),std::abs(vector.y()),std::abs(vector.z())});
      if (scale==0.0) sourceError(origin,function+" requires a nonzero direction.");
      vector/=scale;
      vector/=std::hypot(vector.x(),vector.y(),vector.z());
      return vector;
   };
   constexpr double radians=3.14159265358979323846/180.0;
   Tuple result;
   if (function=="select") {
      if (arguments.size()!=3 && arguments.size()!=4)
         sourceError(origin,"select requires three or four scalar arguments.");
      for (size_t index=0;index<arguments.size();++index) number(index);
      const double predicate=number(0);
      const size_t selected=predicate<0.0 ? 1U : arguments.size()==3 || predicate==0.0 ? 2U : 3U;
      result={number(selected)};
   } else if (isVectorFunction(function) || function=="vdot" || function=="vlength") {
      arity(function=="vnormalize" || function=="vlength" ? 1U : function=="vaxis_rotate" ? 3U : 2U);
      const auto first=vectorArgument(0);
      if (function=="vlength") result={std::hypot(first.x(),first.y(),first.z())};
      else if (function=="vdot") result={first*vectorArgument(1)};
      else {
         osg::Vec3d value;
         if (function=="vnormalize") value=unit(first);
         else if (function=="vcross") value=first^vectorArgument(1);
         else if (function=="vaxis_rotate")
            value=first*osg::Matrixd::rotate(number(2)*radians,unit(vectorArgument(1)));
         else {
            const auto angles=vectorArgument(1);
            value=first*(osg::Matrixd::rotate(angles.x()*radians,osg::Vec3d(1,0,0))*
               osg::Matrixd::rotate(angles.y()*radians,osg::Vec3d(0,1,0))*
               osg::Matrixd::rotate(angles.z()*radians,osg::Vec3d(0,0,1)));
         }
         result={value.x(),value.y(),value.z()};
      }
   } else if (function=="min" || function=="max") {
      if (arguments.size()<2) sourceError(origin,function+" requires at least two arguments.");
      double value=number(0);
      for (size_t index=1;index<arguments.size();++index)
         value=function=="min" ? std::min(value,number(index)) : std::max(value,number(index));
      result={value};
   } else if (function=="atan2" || function=="div" || function=="mod" || function=="pow") {
      arity(2); const double a=number(0),b=number(1);
      if ((function=="div" || function=="mod") && b==0.0)
         sourceError(origin,"Division by zero in "+function+".");
      if (function=="atan2") result={std::atan2(a,b)};
      else if (function=="div") result={std::trunc(a/b)};
      else if (function=="mod") result={std::fmod(a,b)};
      else {
         if (a==0.0 && b==0.0) sourceError(origin,"Invalid zero-to-zero power in pow.");
         result={std::pow(a,b)};
      }
   } else {
      arity(1); const double a=number(0); double value=0;
      if (function=="abs") value=std::abs(a);
      else if (function=="acos") value=std::acos(a);
      else if (function=="acosh") value=std::acosh(a);
      else if (function=="asin") value=std::asin(a);
      else if (function=="asinh") value=std::asinh(a);
      else if (function=="atan") value=std::atan(a);
      else if (function=="atanh") value=std::atanh(a);
      else if (function=="ceil") value=std::ceil(a);
      else if (function=="cos") value=std::cos(a);
      else if (function=="cosh") value=std::cosh(a);
      else if (function=="degrees") value=a/radians;
      else if (function=="exp") value=std::exp(a);
      else if (function=="floor") value=std::floor(a);
      else if (function=="int") value=std::trunc(a);
      else if (function=="ln") value=std::log(a);
      else if (function=="log") value=std::log10(a);
      else if (function=="radians") value=a*radians;
      else if (function=="sin") value=std::sin(a);
      else if (function=="sinh") value=std::sinh(a);
      else if (function=="sqrt") value=std::sqrt(a);
      else if (function=="tan") value=std::tan(a);
      else if (function=="tanh") value=std::tanh(a);
      else sourceError(origin,"Unsupported numeric function '"+function+"'.");
      result={value};
   }
   for (const double value:result)
      if (!std::isfinite(value)) sourceError(origin,"Invalid domain or nonfinite result in "+function+".");
   return result;
}

Tuple Parser::colorValue()
{
   take("color");
   QString kind;
   if (token.text=="rgb" || token.text=="rgbf" || token.text=="rgbt" || token.text=="rgbft") { kind=token.text; next(); }
   auto channels=value();
   if (kind.isEmpty() && channels.size()==5) return channels;
   if (kind.isEmpty()) kind="rgb";
   const size_t needed=kind=="rgb" ? 3 : kind=="rgbft" ? 5 : 4;
   if (channels.size()==1) channels.resize(needed,channels.front());
   if (channels.size()!=needed) fail("Wrong component count for "+kind+".");
   if (needed==3) channels.resize(5,0.0);
   else if (kind=="rgbf") channels.push_back(0.0);
   else if (kind=="rgbt") channels.insert(channels.begin()+3,0.0);
   return channels;
}

Material Parser::materialBlock(const QString &kind,bool leaveEnd)
{
   expect(kind); expect("{"); Material result;
   prepareDirectives();
   if (token.kind==Token::Word) {
      if (const auto *named=symbol<MaterialSymbol>(token,token.text)) {
         if (named->first!=kind && !(kind=="texture" && (named->first=="pigment" || named->first=="finish")))
            fail("Material identifier has a different declaration type.");
         result=named->second; next();
      }
   }
   while (!closeBlock(leaveEnd)) {
      if (token.kind==Token::End) fail("Unterminated material.");
      const auto *namedComponent=token.kind==Token::Word ? symbol<MaterialSymbol>(token,token.text) : nullptr;
      if (kind=="texture" && (token.text=="pigment" || token.text=="finish")) {
         const auto part=token.text; result.overlay(materialBlock(part));
      } else if (kind=="texture" && namedComponent &&
                 (namedComponent->first=="pigment" || namedComponent->first=="finish")) {
         result.overlay(namedComponent->second); next();
      } else if (kind=="pigment") {
         const auto c=colorValue();
         result.color=osg::Vec4(float(c[0]),float(c[1]),float(c[2]),float(std::clamp(1.0-c[3]-c[4],0.0,1.0)));
      } else if (kind=="finish") {
         const auto property=word(); const auto number=scalar();
         if (property=="ambient") result.ambient=float(number);
         else if (property=="diffuse") result.diffuse=float(number);
         else if (property=="phong" || property=="specular") result.specular=float(number);
         else if (property=="phong_size") result.power=float(number);
         else if (property=="roughness" && number>0) result.power=float(std::clamp(2.0/(number*number)-2.0,0.0,128.0));
         else fail("Unsupported finish property '"+property+"'.");
      } else fail("Unsupported texture construct '"+token.text+"'.");
   }
   return result;
}
}
