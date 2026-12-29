%option c++
%option yyclass="Lexer"

%{

#include "lexer.hpp"

%}

WS              [ \t\r\v]+
DIGIT           [0-9]
CHARS           [A-Za-z_]
DIGIT_AND_CHARS [A-Za-z0-9_]
COMM            "//".*"\n"
MULCOMM         "/*"([^*]|\*+[^*/])*\*+"/"
STR             \"[^"]*\"
CHAR            \'([^'\\]|\\[A-Za-z0-9])\'

%%

\n                        nextRow();
{WS}                      nextCol(yyleng);

{DIGIT}+                  return processLiteralInt(yyleng);
{DIGIT}+"."{DIGIT}+       return processLiteralFloat(yyleng);
"."{DIGIT}+               return processLiteralFloat(yyleng);

{STR}                     return processLiteralString(yyleng);
{CHAR}                    return processLiteralChar(yyleng);

{COMM}                    nextCol(yyleng);
{MULCOMM}                 nextCol(yyleng);

"func"                    return processKWFunc(yyleng);
"let"                     return processKWLet(yyleng);
"ref"                     return processKWRef(yyleng);
"return"                  return processKWReturn(yyleng);
"new"                     return processKWNew(yyleng);
"class"                   return processKWClass(yyleng);
"operator"                return processKWOperator(yyleng);
"import"                  return processKWImport(yyleng);
"throw"                   return processKWThrow(yyleng);
"if"                      return processKWIf(yyleng);
"else"                    return processKWElse(yyleng);
"in"                      return processKWIn(yyleng);
"for"                     return processKWFor(yyleng);
"while"                   return processKWWhile(yyleng);
"null"                    return processKWNull(yyleng);
"true"                    return processKWTrue(yyleng);
"false"                   return processKWFalse(yyleng);

":"                       return processColon(yyleng);
"->"                      return processLeftArrow(yyleng);
"<-"                      return processMove(yyleng);

"+"                       return processPlus(yyleng);
"-"                       return processMinus(yyleng);
"*"                       return processMultiplication(yyleng);
"/"                       return processDivision(yyleng);
"="                       return processAssignment(yyleng);
"<"                       return processLess(yyleng);
">"                       return processGreater(yyleng);
"%"                       return processRemainder(yyleng);

"+="                      return processPlusAssingment(yyleng);
"-="                      return processMinusAssingment(yyleng);
"*="                      return processMultiplicationAssingment(yyleng);
"/="                      return processDivisionAssingment(yyleng);
"%="                      return processRemainderAssingment(yyleng);
"<="                      return processLessEqual(yyleng);
">="                      return processGreaterEqual(yyleng);
"=="                      return processEqual(yyleng);
"!="                      return processNotEqual(yyleng);

"!"                       return processLogicalNot(yyleng);
"or"                      return processLogicalOr(yyleng);
"and"                     return processLogicalAnd(yyleng);

"~"                       return processBitwiseNot(yyleng);
"&"                       return processBitwiseAnd(yyleng);
"|"                       return processBitwiseOr(yyleng);
"^"                       return processBitwiseXor(yyleng);
"<<"                      return processBitwiseLeft(yyleng);
">>"                      return processBitwiseRight(yyleng);

"&="                      return processBitwiseAndAssingment(yyleng);
"|="                      return processBitwiseOrAssingment(yyleng);
"^="                      return processBitwiseXorAssingment(yyleng);
"<<="                     return processBitwiseLeftAssingment(yyleng);
">>="                     return processBitwiseRightAssingment(yyleng);

"++"                      return processIncrement(yyleng);
"--"                      return processDecrement(yyleng);

"("                       return processLP(yyleng);
")"                       return processRP(yyleng);
"{"                       return processLB(yyleng);
"}"                       return processRB(yyleng);
"["                       return processLS(yyleng);
"]"                       return processRS(yyleng);

","                       return processComma(yyleng);
";"                       return processScolon(yyleng);
"."                       return processDot(yyleng);

{CHARS}{DIGIT_AND_CHARS}* return processName(yyleng);

.                         processUnknow();

<<EOF>>                   { return 0; }

%%
