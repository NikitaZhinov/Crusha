%language "c++"

%skeleton "lalr1.cc"

%defines
%define api.value.type variant
%define api.value.automove
%define parse.error verbose
%define parse.trace

%param {Driver* driver}

%code requires {
    #include <optional>
    #include <string>
    #include <utility>

    #include "ast.hpp"

    class Driver;
}

%code {
    #include <print>
    #include <string_view>
    
    #include "driver.hpp"

    namespace yy {
        parser::token_type yylex(parser::semantic_type* yylval, Driver* driver);
    }
}

%token
    KW_FUNC                   "func"
    KW_LET                    "let"
    KW_REF                    "ref"
    KW_RETURN                 "return"
    KW_NEW                    "new"
    KW_CLASS                  "class"
    KW_OPERATOR               "operator"
    KW_IMPORT                 "import"
    KW_THROW                  "throw"
    KW_IF                     "if"
    KW_ELSE                   "else"
    KW_FOR                    "for"
    KW_WHILE                  "while"
    KW_IN                     "in"
    KW_NULL                   "null"
    KW_STATIC                 "static"
    KW_OVERRIDE               "override"
    KW_VIRTUAL                "virtual"
    KW_TRUE                   "true"
    KW_FALSE                  "false"

    PLUS                      "+"
    MINUS                     "-"
    MULTIPLICATION            "*"
    DIVISION                  "/"
    ASSIGNMENT                "="
    LESS                      "<"
    GREATER                   ">"
    REMAINDER                 "%"

    PLUS_ASSIGNMENT           "+="
    MINUS_ASSIGNMENT          "-="
    MULTIPLICATION_ASSIGNMENT "*="
    DIVISION_ASSIGNMENT       "/="
    REMAINDER_ASSIGNMENT      "%="
    
    LOGICAL_NOT               "!"
    LOGICAL_OR                "or"
    LOGICAL_AND               "and"

    LESS_EQUAL                "<="
    GREATER_EQUAL             ">="
    NOT_EQUAL                 "!="
    EQUAL                     "=="
    
    BITWISE_NOT               "~"
    BITWISE_AND               "&"
    BITWISE_OR                "|"
    BITWISE_XOR               "^"
    BITWISE_LEFT              "<<"
    BITWISE_RIGHT             ">>"

    BITWISE_AND_ASSIGNMENT    "&="
    BITWISE_OR_ASSIGNMENT     "|="
    BITWISE_XOR_ASSIGNMENT    "^="
    BITWISE_LEFT_ASSIGNMENT   "<<="
    BITWISE_RIGHT_ASSIGNMENT  ">>="

    INCREMENT                 "++"
    DECREMENT                 "--"

    MOVE                      "<-"

    LP                        "("
    RP                        ")"
    LB                        "{"
    RB                        "}"
    LS                        "["
    RS                        "]"

    COMMA                     ","
    SCOLON                    ";"
    COLON                     ":"
    DOT                       "."
    
    LEFT_ARROW                "->"

    UNKNOW
;

%token <std::string> NAME
%token <std::string> LITERAL_INT
%token <std::string> LITERAL_FLOAT
%token <std::string> LITERAL_STRING
%token <std::string> LITERAL_CHAR

%type <ast::node_ptr_t>          module import_expration create_function_expration create_class_expration full_variable_expration variable_expration scope statement expration operation create_virtual_method_expration
%type <ast::node_ptr_t>          logical_or_operation logical_and_operation bitwise_or_operation bitwise_and_operation equal_operation relational_operation bitwise_shift_operation add_sub_operation
%type <ast::node_ptr_t>          mult_sub_rem_operation prefix_operation postfix_operation operand literal create_operator_expration module_statement operation_expration bitwise_xor_operation
%type <ast::node_ptr_t>          class_statement conditional_expration loop_expration conditional_else_if_expration short_variable_expration
%type <ast::node_list_t>         module_statements function_variable_list statements class_statements operation_list function_variable_expration operations conditional_else_if_exprations
%type <std::vector<std::string>> generic_params_list member_access_operation create_generic_params_expration

%start module

%%

module :
      module_statements                                                                                    { driver->setAst(ast::makeModule(driver->getFileName(), $1)); }
    | %empty                                                                                               { driver->setAst(ast::makeModule(driver->getFileName(), {})); }

module_statements :
      module_statements module_statement                                                                   { $$ = $1; $$.push_back($2); }
    | module_statement                                                                                     { $$.push_back($1); }

module_statement :
      import_expration                                                                                     { $$ = $1; }
    | create_function_expration                                                                            { $$ = $1; }
    | create_class_expration                                                                               { $$ = $1; }

import_expration :
      KW_IMPORT NAME SCOLON                                                                                { $$ = ast::makeImport($2); }

create_function_expration :
      KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP scope                                  { $$ = ast::makeFunction($2, $3, $5, "void", $7); }
    | KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP LEFT_ARROW NAME scope                  { $$ = ast::makeFunction($2, $3, $5, $8, $9); }
    | KW_STATIC KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP scope                        { $$ = ast::makeFunction($3, $4, $6, "void", $8, true); }
    | KW_STATIC KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP LEFT_ARROW NAME scope        { $$ = ast::makeFunction($3, $4, $6, $9, $10, true); }
    | KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP LEFT_ARROW KW_REF NAME scope           { $$ = ast::makeFunction($2, $3, $5, $9, $10, false, false, true); }
    | KW_STATIC KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP LEFT_ARROW KW_REF NAME scope { $$ = ast::makeFunction($3, $4, $6, $10, $11, true, false, true); }

create_generic_params_expration :
      LESS generic_params_list GREATER                                                                     { $$ = $2; }
    | %empty                                                                                               { $$ = {}; }
    
generic_params_list :
      generic_params_list COMMA NAME                                                                       { $$ = $1; $$.push_back($3); }
    | NAME                                                                                                 { $$.push_back($1); }

function_variable_expration :
      function_variable_list                                                                               { $$ = $1; }
    | %empty                                                                                               { $$ = {}; }

function_variable_list :
      function_variable_list COMMA full_variable_expration                                                 { $$ = $1; $$.push_back($3); }
    | full_variable_expration                                                                              { $$.push_back($1); }

full_variable_expration :
      KW_LET NAME COLON NAME                                                                               { $$ = ast::makeVariable(ast::VariableKind::OBJECT, $2, $4); }
    | KW_REF NAME COLON NAME                                                                               { $$ = ast::makeVariable(ast::VariableKind::REFERENCE, $2, $4); }

short_variable_expration :
      KW_LET NAME                                                                                          { $$ = ast::makeVariable(ast::VariableKind::OBJECT, $2, ""); }
    | KW_REF NAME                                                                                          { $$ = ast::makeVariable(ast::VariableKind::REFERENCE, $2, ""); }

variable_expration :
      full_variable_expration                                                                              { $$ = $1; }
    | short_variable_expration                                                                             { $$ = $1; }

scope :
      LB RB                                                                                                { $$ = ast::makeScope({}); }
    | LB statements RB                                                                                     { $$ = ast::makeScope($2); }

statements :
      statements statement                                                                                 { $$ = $1; $$.push_back($2); }
    | statement                                                                                            { $$.push_back($1); }

statement :
      expration SCOLON                                                                                     { $$ = $1; }
    | scope                                                                                                { $$ = $1; }
    | conditional_expration                                                                                { $$ = $1; }
    | loop_expration                                                                                       { $$ = $1; }

conditional_expration :
      KW_IF operation scope                                                                                { $$ = ast::makeIf($2, $3, {}, nullptr); }
    | KW_IF operation scope KW_ELSE scope                                                                  { $$ = ast::makeIf($2, $3, {}, $5); }
    | KW_IF operation scope conditional_else_if_exprations                                                 { $$ = ast::makeIf($2, $3, $4, nullptr); }
    | KW_IF operation scope conditional_else_if_exprations KW_ELSE scope                                   { $$ = ast::makeIf($2, $3, $4, $6); }

conditional_else_if_exprations :
      conditional_else_if_exprations conditional_else_if_expration                                         { $$ = $1; $$.push_back($2); }
    | conditional_else_if_expration                                                                        { $$.push_back($1); }

conditional_else_if_expration :
    KW_ELSE KW_IF operation scope                                                                          { $$ = ast::makeElseIf($3, $4); }

loop_expration :
      KW_FOR variable_expration KW_IN operation scope                                                      { $$ = ast::makeFor($2, $4, $5); }
    | KW_WHILE operation scope                                                                             { $$ = ast::makeWhile($2, $3); }
    
expration :
      operation_expration                                                                                  { $$ = $1; }
    | %empty                                                                                               { $$ = nullptr; }

operation_expration :
      operation                                                                                            { $$ = $1; }
    | KW_THROW NAME LP operation_list RP                                                                   { $$ = ast::makeThrow($2, $4); }
    | KW_RETURN operation                                                                                  { $$ = ast::makeReturn($2); }
    | KW_RETURN                                                                                            { $$ = ast::makeReturn(nullptr); }

operation_list :
      operations                                                                                           { $$ = $1; }
    | %empty                                                                                               { $$ = {}; }

operations :
      operations COMMA operation                                                                           { $$ = $1; $$.push_back($3); }
    | operation                                                                                            { $$.push_back($1); }

operation :
      logical_or_operation ASSIGNMENT operation                                                            { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::ASSIGNMENT, $3); }
    | logical_or_operation PLUS_ASSIGNMENT operation                                                       { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::PLUS_ASSIGNMENT, $3); }
    | logical_or_operation MINUS_ASSIGNMENT operation                                                      { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::MINUS_ASSIGNMENT, $3); }
    | logical_or_operation MULTIPLICATION_ASSIGNMENT operation                                             { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::MULTIPLICATION_ASSIGNMENT, $3); }
    | logical_or_operation DIVISION_ASSIGNMENT operation                                                   { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::DIVISION_ASSIGNMENT, $3); }
    | logical_or_operation REMAINDER_ASSIGNMENT operation                                                  { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::REMAINDER_ASSIGNMENT, $3); }
    | logical_or_operation BITWISE_AND_ASSIGNMENT operation                                                { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_AND_ASSIGNMENT, $3); }
    | logical_or_operation BITWISE_OR_ASSIGNMENT operation                                                 { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_OR_ASSIGNMENT, $3); }
    | logical_or_operation BITWISE_XOR_ASSIGNMENT operation                                                { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_XOR_ASSIGNMENT, $3); }
    | logical_or_operation BITWISE_LEFT_ASSIGNMENT operation                                               { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_LEFT_ASSIGNMENT, $3); }
    | logical_or_operation BITWISE_RIGHT_ASSIGNMENT operation                                              { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_RIGHT_ASSIGNMENT, $3); }
    | logical_or_operation MOVE operation                                                                  { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::MOVE, $3); }
    | logical_or_operation                                                                                 { $$ = $1; }

logical_or_operation :
      logical_or_operation LOGICAL_OR logical_and_operation                                                { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::LOGICAL_OR, $3); }
    | logical_and_operation                                                                                { $$ = $1; }

logical_and_operation :
      logical_and_operation LOGICAL_AND bitwise_or_operation                                               { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::LOGICAL_AND, $3); }
    | bitwise_or_operation                                                                                 { $$ = $1; }

bitwise_or_operation :
      bitwise_or_operation BITWISE_OR bitwise_xor_operation                                                { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_OR, $3); }
    | bitwise_xor_operation                                                                                { $$ = $1; }

bitwise_xor_operation :
      bitwise_xor_operation BITWISE_XOR bitwise_and_operation                                              { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_XOR, $3); }
    | bitwise_and_operation                                                                                { $$ = $1; }
    
bitwise_and_operation :
      bitwise_and_operation BITWISE_AND equal_operation                                                    { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_AND, $3); }
    | equal_operation                                                                                      { $$ = $1; }

equal_operation :
      equal_operation EQUAL relational_operation                                                           { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::EQUAL, $3); }
    | equal_operation NOT_EQUAL relational_operation                                                       { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::NOT_EQUAL, $3); }
    | relational_operation                                                                                 { $$ = $1; }

relational_operation :
      relational_operation LESS bitwise_shift_operation                                                    { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::LESS, $3); }
    | relational_operation LESS_EQUAL bitwise_shift_operation                                              { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::LESS_EQUAL, $3); }
    | relational_operation GREATER bitwise_shift_operation                                                 { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::GREATER, $3); }
    | relational_operation GREATER_EQUAL bitwise_shift_operation                                           { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::GREATER_EQUAL, $3); }
    | bitwise_shift_operation                                                                              { $$ = $1; }

bitwise_shift_operation :
      bitwise_shift_operation BITWISE_LEFT add_sub_operation                                               { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_LEFT, $3); }
    | bitwise_shift_operation BITWISE_RIGHT add_sub_operation                                              { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::BITWISE_RIGHT, $3); }
    | add_sub_operation                                                                                    { $$ = $1; }

add_sub_operation :
      add_sub_operation PLUS mult_sub_rem_operation                                                        { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::SUM, $3); }
    | add_sub_operation MINUS mult_sub_rem_operation                                                       { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::DIFFERENCE, $3); }
    | mult_sub_rem_operation                                                                               { $$ = $1; }

mult_sub_rem_operation :
      mult_sub_rem_operation MULTIPLICATION prefix_operation                                               { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::MULTIPLICATION, $3); }
    | mult_sub_rem_operation DIVISION prefix_operation                                                     { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::DIVISION, $3); }
    | mult_sub_rem_operation REMAINDER prefix_operation                                                    { $$ = ast::makeBinaryOperator($1, ast::BinaryOperatorKind::REMAINDER, $3); }
    | prefix_operation                                                                                     { $$ = $1; }

prefix_operation :
      INCREMENT postfix_operation                                                                          { $$ = ast::makeUnaryOperator(ast::UnaryOperatorKind::PRE_INCREMENT, $2); }
    | DECREMENT postfix_operation                                                                          { $$ = ast::makeUnaryOperator(ast::UnaryOperatorKind::PRE_DECREMENT, $2); }
    | PLUS postfix_operation                                                                               { $$ = ast::makeUnaryOperator(ast::UnaryOperatorKind::PLUS, $2); }
    | MINUS postfix_operation                                                                              { $$ = ast::makeUnaryOperator(ast::UnaryOperatorKind::MINUS, $2); }
    | LOGICAL_NOT postfix_operation                                                                        { $$ = ast::makeUnaryOperator(ast::UnaryOperatorKind::LOGICAL_NOT, $2); }
    | BITWISE_NOT postfix_operation                                                                        { $$ = ast::makeUnaryOperator(ast::UnaryOperatorKind::BITWISE_NOT, $2); }
    | postfix_operation                                                                                    { $$ = $1; }

postfix_operation :
      operand INCREMENT                                                                                    { $$ = ast::makeUnaryOperator(ast::UnaryOperatorKind::POST_INCREMENT, $1); }
    | operand DECREMENT                                                                                    { $$ = ast::makeUnaryOperator(ast::UnaryOperatorKind::POST_DECREMENT, $1); }
    | operand LP operation_list RP                                                                         { $$ = ast::makeBracketOperator($1, ast::BracketOperatorKind::CALL, $3); }
    | operand LS operations RS                                                                             { $$ = ast::makeBracketOperator($1, ast::BracketOperatorKind::SUBSCRIPT, $3); }
    | operand DOT member_access_operation                                                                  { $$ = ast::makeMemberAccessOperator($1, $3); }
    | operand                                                                                              { $$ = $1; }

member_access_operation :
      member_access_operation DOT NAME                                                                     { $$ = $1; $$.push_back($3); }
    | NAME                                                                                                 { $$.push_back($1); }

operand :
      NAME                                                                                                 { $$ = ast::makeName($1); }
    | literal                                                                                              { $$ = $1; }
    | KW_NULL                                                                                              { $$ = ast::makeNull(); }
    | LP operation RP                                                                                      { $$ = $2; }
    | KW_NEW NAME LP operation_list RP                                                                     { $$ = ast::makeNew($2, $4); }
    | variable_expration                                                                                   { $$ = $1; }

literal :
      LITERAL_INT                                                                                          { $$ = ast::makeLiteral(ast::LiteralKind::INT, $1); }
    | LITERAL_FLOAT                                                                                        { $$ = ast::makeLiteral(ast::LiteralKind::FLOAT, $1); }
    | LITERAL_STRING                                                                                       { $$ = ast::makeLiteral(ast::LiteralKind::STRING, $1); }
    | LITERAL_CHAR                                                                                         { $$ = ast::makeLiteral(ast::LiteralKind::CHAR, $1); }

create_class_expration :
      KW_CLASS NAME create_generic_params_expration LB class_statements RB                                 { $$ = ast::makeClass($2, $3, $5); }

class_statements :
      class_statements class_statement                                                                     { $$ = $1; $$.push_back($2); }
    | %empty                                                                                               { $$ = {}; }

class_statement :
      full_variable_expration                                                                              { $$ = $1; }
    | create_function_expration                                                                            { $$ = $1; }
    | create_virtual_method_expration                                                                      { $$ = $1; }
    | create_operator_expration                                                                            { $$ = $1; }

create_virtual_method_expration :
      KW_VIRTUAL KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP scope                         { $$ = ast::makeFunction($3, $4, $6, "void", $8, false, true); }
    | KW_VIRTUAL KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP LEFT_ARROW NAME scope         { $$ = ast::makeFunction($3, $4, $6, $9, $10, false, true); }
    | KW_VIRTUAL KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP LEFT_ARROW KW_REF NAME scope  { $$ = ast::makeFunction($3, $4, $6, $10, $11, false, true, true); }
    | KW_VIRTUAL KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP SCOLON                        { $$ = ast::makeFunction($3, $4, $6, "void", nullptr, false, true); }
    | KW_VIRTUAL KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP LEFT_ARROW NAME SCOLON        { $$ = ast::makeFunction($3, $4, $6, $9, nullptr, false, true); }
    | KW_VIRTUAL KW_FUNC NAME create_generic_params_expration LP function_variable_expration RP LEFT_ARROW KW_REF NAME SCOLON { $$ = ast::makeFunction($3, $4, $6, $10, nullptr, false, true, true); }

create_operator_expration :
      KW_OPERATOR INCREMENT LP RP scope                                                                    { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_INCREMENT, {}, "void", $5); }
    | KW_OPERATOR INCREMENT LP RP LEFT_ARROW NAME scope                                                    { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_INCREMENT, {}, $6, $7); }
    | KW_OPERATOR INCREMENT LP RP LEFT_ARROW KW_REF NAME scope                                             { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_INCREMENT, {}, $7, $8, false, true); }
    | KW_OPERATOR DECREMENT LP RP scope                                                                    { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DECREMENT, {}, "void", $5); }
    | KW_OPERATOR DECREMENT LP RP LEFT_ARROW NAME scope                                                    { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DECREMENT, {}, $6, $7); }
    | KW_OPERATOR DECREMENT LP RP LEFT_ARROW KW_REF NAME scope                                             { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DECREMENT, {}, $7, $8, false, true); }
    | KW_OPERATOR LP RP LP function_variable_expration RP scope                                            { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_CALL, $5, "void", $7); }
    | KW_OPERATOR LP RP LP function_variable_expration RP LEFT_ARROW NAME scope                            { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_CALL, $5, $8, $9); }
    | KW_OPERATOR LP RP LP function_variable_expration RP LEFT_ARROW KW_REF NAME scope                     { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_CALL, $5, $9, $10, false, true); }
    | KW_STATIC KW_OPERATOR LP RP LP function_variable_expration RP scope                                  { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_CALL, $6, "void", $8, true); }
    | KW_STATIC KW_OPERATOR LP RP LP function_variable_expration RP LEFT_ARROW NAME scope                  { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_CALL, $6, $9, $10, true); }
    | KW_STATIC KW_OPERATOR LP RP LP function_variable_expration RP LEFT_ARROW KW_REF NAME scope           { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_CALL, $6, $10, $11, true, true); }
    | KW_OPERATOR LS RS LP function_variable_expration RP scope                                            { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_INDEX, $5, "void", $7); }
    | KW_OPERATOR LS RS LP function_variable_expration RP LEFT_ARROW NAME scope                            { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_INDEX, $5, $8, $9); }
    | KW_OPERATOR LS RS LP function_variable_expration RP LEFT_ARROW KW_REF NAME scope                     { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_INDEX, $5, $9, $10, false, true); }
    | KW_OPERATOR MINUS LP RP scope                                                                        { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_MINUS, {}, "void", $5); }
    | KW_OPERATOR MINUS LP RP LEFT_ARROW NAME scope                                                        { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_MINUS, {}, $6, $7); }
    | KW_OPERATOR MINUS LP RP LEFT_ARROW KW_REF NAME scope                                                 { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_MINUS, {}, $7, $8, false, true); }
    | KW_OPERATOR LOGICAL_NOT LP RP scope                                                                  { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_LOGICAL_NOT, {}, "void", $5); }
    | KW_OPERATOR LOGICAL_NOT LP RP LEFT_ARROW NAME scope                                                  { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_LOGICAL_NOT, {}, $6, $7); }
    | KW_OPERATOR LOGICAL_NOT LP RP LEFT_ARROW KW_REF NAME scope                                           { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_LOGICAL_NOT, {}, $7, $8, false, true); }
    | KW_OPERATOR BITWISE_NOT LP RP scope                                                                  { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_NOT, {}, "void", $5); }
    | KW_OPERATOR BITWISE_NOT LP RP LEFT_ARROW NAME scope                                                  { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_NOT, {}, $6, $7); }
    | KW_OPERATOR BITWISE_NOT LP RP LEFT_ARROW KW_REF NAME scope                                           { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_NOT, {}, $7, $8, false, true); }
    | KW_OPERATOR MULTIPLICATION LP full_variable_expration RP scope                                       { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_MULTIPLICATION, {$4}, "void", $6); }
    | KW_OPERATOR MULTIPLICATION LP full_variable_expration RP LEFT_ARROW NAME scope                       { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_MULTIPLICATION, {$4}, $7, $8); }
    | KW_OPERATOR MULTIPLICATION LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_MULTIPLICATION, {$4}, $8, $9, false, true); }
    | KW_OPERATOR DIVISION LP full_variable_expration RP scope                                             { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DIVISION, {$4}, "void", $6); }
    | KW_OPERATOR DIVISION LP full_variable_expration RP LEFT_ARROW NAME scope                             { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DIVISION, {$4}, $7, $8); }
    | KW_OPERATOR DIVISION LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                      { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DIVISION, {$4}, $8, $9, false, true); }
    | KW_OPERATOR REMAINDER LP full_variable_expration RP scope                                            { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_REMAINDER, {$4}, "void", $6); }
    | KW_OPERATOR REMAINDER LP full_variable_expration RP LEFT_ARROW NAME scope                            { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_REMAINDER, {$4}, $7, $8); }
    | KW_OPERATOR REMAINDER LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                     { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_REMAINDER, {$4}, $8, $9, false, true); }
    | KW_OPERATOR PLUS LP full_variable_expration RP scope                                                 { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_SUM, {$4}, "void", $6); }
    | KW_OPERATOR PLUS LP full_variable_expration RP LEFT_ARROW NAME scope                                 { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_SUM, {$4}, $7, $8); }
    | KW_OPERATOR PLUS LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                          { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_SUM, {$4}, $8, $9, false, true); }
    | KW_OPERATOR MINUS LP full_variable_expration RP scope                                                { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DIFFERENCE, {$4}, "void", $6); }
    | KW_OPERATOR MINUS LP full_variable_expration RP LEFT_ARROW NAME scope                                { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DIFFERENCE, {$4}, $7, $8); }
    | KW_OPERATOR MINUS LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                         { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_DIFFERENCE, {$4}, $8, $9, false, true); }
    | KW_OPERATOR BITWISE_LEFT LP full_variable_expration RP scope                                         { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_LEFT, {$4}, "void", $6); }
    | KW_OPERATOR BITWISE_LEFT LP full_variable_expration RP LEFT_ARROW NAME scope                         { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_LEFT, {$4}, $7, $8); }
    | KW_OPERATOR BITWISE_LEFT LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                  { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_LEFT, {$4}, $8, $9, false, true); }
    | KW_OPERATOR BITWISE_RIGHT LP full_variable_expration RP scope                                        { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_RIGHT, {$4}, "void", $6); }
    | KW_OPERATOR BITWISE_RIGHT LP full_variable_expration RP LEFT_ARROW NAME scope                        { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_RIGHT, {$4}, $7, $8); }
    | KW_OPERATOR BITWISE_RIGHT LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                 { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_RIGHT, {$4}, $8, $9, false, true); }
    | KW_OPERATOR LESS LP full_variable_expration RP scope                                                 { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_LESS, {$4}, "Bool", $6); }
    | KW_OPERATOR GREATER LP full_variable_expration RP scope                                              { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_GREATER, {$4}, "Bool", $6); }
    | KW_OPERATOR EQUAL LP full_variable_expration RP scope                                                { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_EQUAL, {$4}, "Bool", $6); }
    | KW_OPERATOR NOT_EQUAL LP full_variable_expration RP scope                                            { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_NOT_EQUAL, {$4}, "Bool", $6); }
    | KW_OPERATOR BITWISE_AND LP full_variable_expration RP scope                                          { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_AND, {$4}, "void", $6); }
    | KW_OPERATOR BITWISE_AND LP full_variable_expration RP LEFT_ARROW NAME scope                          { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_AND, {$4}, $7, $8); }
    | KW_OPERATOR BITWISE_AND LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                   { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_AND, {$4}, $8, $9, false, true); }
    | KW_OPERATOR BITWISE_XOR LP full_variable_expration RP scope                                          { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_XOR, {$4}, "void", $6); }
    | KW_OPERATOR BITWISE_XOR LP full_variable_expration RP LEFT_ARROW NAME scope                          { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_XOR, {$4}, $7, $8); }
    | KW_OPERATOR BITWISE_XOR LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                   { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_XOR, {$4}, $8, $9, false, true); }
    | KW_OPERATOR BITWISE_OR LP full_variable_expration RP scope                                           { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_OR, {$4}, "void", $6); }
    | KW_OPERATOR BITWISE_OR LP full_variable_expration RP LEFT_ARROW NAME scope                           { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_OR, {$4}, $7, $8); }
    | KW_OPERATOR BITWISE_OR LP full_variable_expration RP LEFT_ARROW KW_REF NAME scope                    { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_BITWISE_OR, {$4}, $8, $9, false, true); }
    | KW_OPERATOR LOGICAL_AND LP full_variable_expration RP scope                                          { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_LOGICAL_AND, {$4}, "Bool", $6); }
    | KW_OPERATOR LOGICAL_OR LP full_variable_expration RP scope                                           { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_LOGICAL_OR, {$4}, "Bool", $6); }
    | KW_OPERATOR ASSIGNMENT LP full_variable_expration RP scope                                           { $$ = ast::makeClassOperator(ast::ClassOperatorKind::OP_ASSINGMENT, {$4}, "", $6); }
     
%%

namespace yy {
    parser::token_type yylex(parser::semantic_type* yylval, Driver* driver) {
        return driver->yylex(yylval);
    }

    void parser::error(const std::string& err) {
        std::println("{}", err);
    }
}
