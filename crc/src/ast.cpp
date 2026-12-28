#include "ast.hpp"

import std;

using namespace ast;

ast::Module::Module(std::string name, node_list_t statements) :
    name_(std::move(name)),
    statements_(std::move(statements)) {}

const std::string& ast::Module::getName() const noexcept {
    return name_;
}

const node_list_t& ast::Module::getStatements() const noexcept {
    return statements_;
}

NodeKind ast::Module::getNodeKind() const noexcept {
    return NodeKind::MODULE;
}

ast::Import::Import(std::string module_name) : module_name_(std::move(module_name)) {}

const std::string& ast::Import::getModuleName() const noexcept {
    return module_name_;
}

NodeKind ast::Import::getNodeKind() const noexcept {
    return NodeKind::IMPORT;
}

ast::Function::Function(std::string name, std::vector<std::string> generic_parameters, node_list_t parameters,
                        std::string return_type, std::shared_ptr<Scope> body, bool is_static, bool is_virtual,
                        bool is_return_reference) :
    name_(std::move(name)),
    generic_parameters_(std::move(generic_parameters)),
    parameters_(std::move(parameters)),
    return_type_(std::move(return_type)),
    body_(std::move(body)),
    is_static_(is_static),
    is_virtual_(is_virtual),
    is_return_reference_(is_return_reference) {}

const std::string& ast::Function::getName() const noexcept {
    return name_;
}

const std::vector<std::string>& ast::Function::getGenericParameters() const noexcept {
    return generic_parameters_;
}

const node_list_t& ast::Function::getParameters() const noexcept {
    return parameters_;
}

const std::string& ast::Function::getReturnType() const noexcept {
    return return_type_;
}

const std::shared_ptr<Scope>& ast::Function::getBody() const noexcept {
    return body_;
}

NodeKind ast::Function::getNodeKind() const noexcept {
    return NodeKind::FUNCTION;
}

ast::Variable::Variable(VariableKind kind, std::string name, std::string type) :
    kind_(kind),
    name_(std::move(name)),
    type_(std::move(type)) {}

VariableKind ast::Variable::getKind() const noexcept {
    return kind_;
}

const std::string& ast::Variable::getName() const noexcept {
    return name_;
}

const std::string& ast::Variable::getType() const noexcept {
    return type_;
}

NodeKind ast::Variable::getNodeKind() const noexcept {
    return NodeKind::VARIABLE;
}

ast::Scope::Scope(node_list_t statements) : statements_(std::move(statements)) {}

const node_list_t& ast::Scope::getStatements() const noexcept {
    return statements_;
}

NodeKind ast::Scope::getNodeKind() const noexcept {
    return NodeKind::SCOPE;
}

NodeKind ast::Operator::getNodeKind() const noexcept {
    return NodeKind::OPERATOR;
}

ast::BinaryOperator::BinaryOperator(node_ptr_t left, BinaryOperatorKind kind, node_ptr_t right) :
    left_(std::move(left)),
    kind_(kind),
    right_(std::move(right)) {}

const node_ptr_t& ast::BinaryOperator::getLeft() const noexcept {
    return left_;
}

const node_ptr_t& ast::BinaryOperator::getRgiht() const noexcept {
    return right_;
}

BinaryOperatorKind ast::BinaryOperator::getKind() const noexcept {
    return kind_;
}

OperatorKind ast::BinaryOperator::getOperatorKind() const noexcept {
    return OperatorKind::BINARY_OPERATOR;
}

ast::UnaryOperator::UnaryOperator(UnaryOperatorKind kind, node_ptr_t operand) :
    kind_(kind),
    operand_(std::move(operand)) {}

UnaryOperatorKind ast::UnaryOperator::getKind() const noexcept {
    return kind_;
}

const node_ptr_t& ast::UnaryOperator::getOperand() const noexcept {
    return operand_;
}

OperatorKind ast::UnaryOperator::getOperatorKind() const noexcept {
    return OperatorKind::UNARY_OPERATOR;
}

ast::BracketOperator::BracketOperator(node_ptr_t operand, BracketOperatorKind kind, node_list_t parameters) :
    operand_(std::move(operand)),
    kind_(kind),
    parameters_(std::move(parameters)) {}

const node_ptr_t& ast::BracketOperator::getOperand() const noexcept {
    return operand_;
}

BracketOperatorKind ast::BracketOperator::getKind() const noexcept {
    return kind_;
}

const node_list_t& ast::BracketOperator::getParameters() const noexcept {
    return parameters_;
}

OperatorKind ast::BracketOperator::getOperatorKind() const noexcept {
    return OperatorKind::BRACKET_OPERATOR;
}

ast::MemberAccessOperator::MemberAccessOperator(node_ptr_t operand, std::vector<std::string> members) :
    operand_(std::move(operand)),
    members_(std::move(members)) {}

const node_ptr_t& ast::MemberAccessOperator::getOperand() const noexcept {
    return operand_;
}

const std::vector<std::string>& ast::MemberAccessOperator::getMembers() const noexcept {
    return members_;
}

OperatorKind ast::MemberAccessOperator::getOperatorKind() const noexcept {
    return OperatorKind::MEMBER_ACCESS_OPERATOR;
}

ast::New::New(std::string type, node_list_t parameters) :
    type_(std::move(type)),
    parameters_(std::move(parameters)) {}

const std::string& ast::New::getType() const noexcept {
    return type_;
}

const node_list_t& ast::New::getParameters() const noexcept {
    return parameters_;
}

NodeKind ast::New::getNodeKind() const noexcept {
    return NodeKind::NEW;
}

ast::Throw::Throw(std::string type, node_list_t parameters) :
    type_(std::move(type)),
    parameters_(std::move(parameters)) {}

const std::string& ast::Throw::getType() const noexcept {
    return type_;
}

const node_list_t& ast::Throw::getParameters() const noexcept {
    return parameters_;
}

NodeKind ast::Throw::getNodeKind() const noexcept {
    return NodeKind::THROW;
}

ast::Return::Return(node_ptr_t operation) : operation_(std::move(operation)) {}

const node_ptr_t& ast::Return::getOperation() const noexcept {
    return operation_;
}

NodeKind ast::Return::getNodeKind() const noexcept {
    return NodeKind::RETURN;
}

ast::Name::Name(std::string value) : value_(std::move(value)) {}

const std::string& ast::Name::getValue() const noexcept {
    return value_;
}

NodeKind ast::Name::getNodeKind() const noexcept {
    return NodeKind::NAME;
}

ast::Literal::Literal(LiteralKind kind, std::string value) : kind_(kind), value_(std::move(value)) {}

LiteralKind ast::Literal::getKind() const noexcept {
    return kind_;
}

const std::string& ast::Literal::getValue() const noexcept {
    return value_;
}

NodeKind ast::Literal::getNodeKind() const noexcept {
    return NodeKind::LITERAL;
}

ast::Class::Class(std::string name, std::vector<std::string> generic_parameters, node_list_t statements) :
    name_(std::move(name)),
    generic_parameters_(std::move(generic_parameters)),
    statements_(std::move(statements)) {}

const std::string& ast::Class::getName() const noexcept {
    return name_;
}

const std::vector<std::string>& ast::Class::getGenericParameters() const noexcept {
    return generic_parameters_;
}

const node_list_t& ast::Class::getStatements() const noexcept {
    return statements_;
}

NodeKind ast::Class::getNodeKind() const noexcept {
    return NodeKind::CLASS;
}

ast::ClassOperator::ClassOperator(ClassOperatorKind kind, node_list_t parameters, std::string return_type,
                                  std::shared_ptr<Scope> body, bool is_static, bool is_return_reference) :
    kind_(kind),
    parameters_(std::move(parameters)),
    return_type_(std::move(return_type)),
    body_(std::move(body)),
    is_static_(is_static),
    is_return_reference_(is_return_reference) {}

ClassOperatorKind ast::ClassOperator::getKind() const noexcept {
    return kind_;
}

const node_list_t& ast::ClassOperator::getParameters() const noexcept {
    return parameters_;
}

const std::string& ast::ClassOperator::getReturnType() const noexcept {
    return return_type_;
}

const std::shared_ptr<Scope>& ast::ClassOperator::getBody() const noexcept {
    return body_;
}

NodeKind ast::ClassOperator::getNodeKind() const noexcept {
    return NodeKind::CLASS_OPERATOR;
}

ast::If::If(node_ptr_t conditional, std::shared_ptr<Scope> body, node_list_t else_if_conditionals,
            std::shared_ptr<Scope> else_body) :
    conditional_(std::move(conditional)),
    body_(std::move(body)),
    else_if_conditionals_(std::move(else_if_conditionals)),
    else_body_(std::move(else_body)) {}

const node_ptr_t& ast::If::getConditional() const noexcept {
    return conditional_;
}

const std::shared_ptr<Scope>& ast::If::getBody() const noexcept {
    return body_;
}

const node_list_t& ast::If::getElseIfConditionals() const noexcept {
    return else_if_conditionals_;
}

const std::shared_ptr<Scope>& ast::If::getElseBody() const noexcept {
    return else_body_;
}

NodeKind ast::If::getNodeKind() const noexcept {
    return NodeKind::IF;
}

ast::ElseIf::ElseIf(node_ptr_t conditional, std::shared_ptr<Scope> body) :
    conditional_(std::move(conditional)),
    body_(std::move(body)) {}

const node_ptr_t& ast::ElseIf::getConditional() const noexcept {
    return conditional_;
}

const std::shared_ptr<Scope>& ast::ElseIf::getBody() const noexcept {
    return body_;
}

NodeKind ast::ElseIf::getNodeKind() const noexcept {
    return NodeKind::ELSE_IF;
}

ast::For::For(std::shared_ptr<Variable> varialbe, node_ptr_t range_generator, std::shared_ptr<Scope> body) :
    varialbe_(std::move(varialbe)),
    range_generator_(std::move(range_generator)),
    body_(std::move(body)) {}

const std::shared_ptr<Variable>& ast::For::getVariable() const noexcept {
    return varialbe_;
}

const node_ptr_t& ast::For::getRangeGenerator() const noexcept {
    return range_generator_;
}

const std::shared_ptr<Scope>& ast::For::getBody() const noexcept {
    return body_;
}

NodeKind ast::For::getNodeKind() const noexcept {
    return NodeKind::FOR;
}

ast::While::While(node_ptr_t conditional, std::shared_ptr<Scope> body) :
    conditional_(std::move(conditional)),
    body_(std::move(body)) {}

const node_ptr_t& ast::While::getConditional() const noexcept {
    return conditional_;
}

const std::shared_ptr<Scope>& ast::While::getBody() const noexcept {
    return body_;
}

NodeKind ast::While::getNodeKind() const noexcept {
    return NodeKind::WHILE;
}

NodeKind ast::Null::getNodeKind() const noexcept {
    return NodeKind::NULL_;
}

#ifdef AST_PRINT_

void ast::INode::printTab(std::size_t indent) {
    for (std::size_t i = 0; i < indent; ++i) {
        std::print(" ");
    }
}

void ast::Module::print(std::size_t indent) const {
    printTab(indent);
    std::println("Module: name='{}'", name_);

    printTab(indent + 1);
    std::println("Statemets:");
    for (auto&& statement : statements_) {
        statement->print(indent + 2);
    }
}

void ast::Import::print(std::size_t indent) const {
    printTab(indent);
    std::println("Import: module='{}'", module_name_);
}

void ast::Function::print(std::size_t indent) const {
    printTab(indent);
    std::println("Function: name='{}', generics='{}', return_type='{}', is_static='{}'", name_,
                 generic_parameters_, return_type_, is_static_);

    printTab(indent + 1);
    std::println("Body:");
    body_->print(indent + 2);
}

void ast::Variable::print(std::size_t indent) const {
    printTab(indent);
    std::println("Variable: name='{}', type='{}'", name_, type_);
}

void ast::Scope::print(std::size_t indent) const {
    printTab(indent);
    std::println("Scope:");

    printTab(indent + 1);
    std::println("Statements:");
    for (auto&& statement : statements_) {
        statement->print(indent + 2);
    }
}

void ast::BinaryOperator::print(std::size_t indent) const {
    printTab(indent);

    std::string kind;
    switch (kind_) {
        case ASSIGNMENT:
            kind = "=";
            break;

        case PLUS_ASSIGNMENT:
            kind = "+=";
            break;

        case MINUS_ASSIGNMENT:
            kind = "-=";
            break;

        case MULTIPLICATION_ASSIGNMENT:
            kind = "*=";
            break;

        case DIVISION_ASSIGNMENT:
            kind = "/=";
            break;

        case REMAINDER_ASSIGNMENT:
            kind = "%=";
            break;

        case BITWISE_AND_ASSIGNMENT:
            kind = "&=";
            break;

        case BITWISE_OR_ASSIGNMENT:
            kind = "|=";
            break;

        case BITWISE_XOR_ASSIGNMENT:
            kind = "^=";
            break;

        case BITWISE_LEFT_ASSIGNMENT:
            kind = "<<=";
            break;

        case BITWISE_RIGHT_ASSIGNMENT:
            kind = ">>=";
            break;

        case LOGICAL_OR:
            kind = "or";
            break;

        case LOGICAL_AND:
            kind = "and";
            break;

        case BITWISE_OR:
            kind = "|";
            break;

        case BITWISE_XOR:
            kind = "^";
            break;

        case BITWISE_AND:
            kind = "&";
            break;

        case EQUAL:
            kind = "==";
            break;

        case NOT_EQUAL:
            kind = "!=";
            break;

        case LESS:
            kind = "<";
            break;

        case LESS_EQUAL:
            kind = "<=";
            break;

        case GREATER:
            kind = ">";
            break;

        case GREATER_EQUAL:
            kind = ">=";
            break;

        case BITWISE_LEFT:
            kind = "<<";
            break;

        case BITWISE_RIGHT:
            kind = ">>";
            break;

        case SUM:
            kind = "+";
            break;

        case DIFFERENCE:
            kind = "-";
            break;

        case MULTIPLICATION:
            kind = "*";
            break;

        case DIVISION:
            kind = "/";
            break;

        case REMAINDER:
            kind = "%";
            break;

        case MOVE:
            kind = "<-";
            break;

        default:
            throw std::logic_error("unrealized");
    }

    std::println("BinaryOperator: kind='{}'", kind);

    printTab(indent + 1);
    std::println("Left:");
    left_->print(indent + 2);

    printTab(indent + 1);
    std::println("Right:");
    right_->print(indent + 2);
}

void ast::UnaryOperator::print(std::size_t indent) const {
    printTab(indent);

    std::string kind;
    switch (kind_) {
        case PRE_INCREMENT:
            kind = "++a";
            break;

        case PRE_DECREMENT:
            kind = "--a";
            break;

        case PLUS:
            kind = "+";
            break;

        case MINUS:
            kind = "-";
            break;

        case LOGICAL_NOT:
            kind = "!";
            break;

        case BITWISE_NOT:
            kind = "~";
            break;

        case POST_INCREMENT:
            kind = "a++";
            break;

        case POST_DECREMENT:
            kind = "a--";
            break;

        default:
            throw std::logic_error("unrealized");
    }

    std::println("UnaryOperator: kind='{}'", kind);

    printTab(indent + 1);
    std::println("Operand:");
    operand_->print(indent + 2);
}

void ast::BracketOperator::print(std::size_t indent) const {
    printTab(indent);

    std::string kind;

    switch (kind_) {
        case CALL:
            kind = "()";
            break;

        case SUBSCRIPT:
            kind = "[]";
            break;

        default:
            throw std::logic_error("unrealized");
    }

    std::println("BracketOperator: kind='{}'", kind);

    printTab(indent + 1);
    std::println("Operand:");
    operand_->print(indent + 2);

    printTab(indent + 1);
    std::println("Parametrs:");
    for (auto&& parameter : parameters_) {
        parameter->print(indent + 2);
    }
}

void ast::MemberAccessOperator::print(std::size_t indent) const {
    printTab(indent);
    std::println("MemberAccessOperator:");

    printTab(indent + 1);
    std::println("Operand:");
    operand_->print(indent + 2);

    printTab(indent + 1);
    std::println("Members:");
    for (auto&& member : members_) {
        printTab(indent + 2);
        std::println("{}", member);
    }
}

void ast::New::print(std::size_t indent) const {
    printTab(indent);
    std::println("New: type='{}'", type_);

    printTab(indent + 1);
    std::println("Parameters:");
    for (auto&& parameter : parameters_) {
        parameter->print(indent + 2);
    }
}

void ast::Throw::print(std::size_t indent) const {
    printTab(indent);
    std::println("Throw: type='{}'", type_);

    printTab(indent + 1);
    std::println("Parameters:");
    for (auto&& parameter : parameters_) {
        parameter->print(indent + 2);
    }
}

void ast::Return::print(std::size_t indent) const {
    printTab(indent);
    std::println("Return:");

    printTab(indent + 1);
    std::println("Operation:");
    if (operation_) {
        operation_->print(indent + 2);
    }
}

void ast::Name::print(std::size_t indent) const {
    printTab(indent);
    std::println("Name: value='{}'", value_);
}

void ast::Literal::print(std::size_t indent) const {
    printTab(indent);

    std::string kind;
    switch (kind_) {
        case INT:
            kind = "int";
            break;

        case FLOAT:
            kind = "float";
            break;

        case STRING:
            kind = "string";
            break;

        case CHAR:
            kind = "char";
            break;

        default:
            throw std::logic_error("unrealized");
    }

    std::println("Literal: kind='{}', value='{}'", kind, value_);
}

void ast::Class::print(std::size_t indent) const {
    printTab(indent);
    std::println("Class: name='{}', generic_parameters='{}'", name_, generic_parameters_);

    printTab(indent + 1);
    std::println("Statements:");
    for (auto&& statement : statements_) {
        statement->print(indent + 2);
    }
}

void ast::ClassOperator::print(std::size_t indent) const {
    printTab(indent);

    std::string kind;
    switch (kind_) {
        case OP_INCREMENT:
            kind = "++";
            break;

        case OP_DECREMENT:
            kind = "--";
            break;

        case OP_CALL:
            kind = "()";
            break;

        case OP_INDEX:
            kind = "[]";
            break;

        case OP_MINUS:
            kind = "-";
            break;

        case OP_LOGICAL_NOT:
            kind = "!";
            break;

        case OP_BITWISE_NOT:
            kind = "~";
            break;

        case OP_MULTIPLICATION:
            kind = "*";
            break;

        case OP_DIVISION:
            kind = "/";
            break;

        case OP_REMAINDER:
            kind = "%";
            break;

        case OP_SUM:
            kind = "+";
            break;

        case OP_DIFFERENCE:
            kind = "-";
            break;

        case OP_BITWISE_LEFT:
            kind = "<<";
            break;

        case OP_BITWISE_RIGHT:
            kind = ">>";
            break;

        case OP_LESS:
            kind = "<";
            break;

        case OP_GREATER:
            kind = ">";
            break;

        case OP_EQUAL:
            kind = "==";
            break;

        case OP_NOT_EQUAL:
            kind = "!=";
            break;

        case OP_BITWISE_AND:
            kind = "&";
            break;

        case OP_BITWISE_XOR:
            kind = "^";
            break;

        case OP_BITWISE_OR:
            kind = "|";
            break;

        case OP_LOGICAL_AND:
            kind = "and";
            break;

        case OP_LOGICAL_OR:
            kind = "or";
            break;

        case OP_ASSINGMENT:
            kind = "=";
            break;
    }

    std::println("ClassOperator: kind='{}', is_static='{}'", kind, is_static_);
}

void ast::If::print(std::size_t indent) const {
    printTab(indent);
    std::println("If expration:");

    printTab(indent + 1);
    std::println("Conditional:");
    conditional_->print(indent + 2);

    if (!else_if_conditionals_.empty()) {
        printTab(indent + 1);
        std::println("Else-if conditionals:");
        for (auto&& cond : else_if_conditionals_) {
            cond->print(indent + 2);
        }
    }

    if (else_body_) {
        printTab(indent + 1);
        std::println("Else body:");
        else_body_->print(indent + 2);
    }
}

void ast::ElseIf::print(std::size_t indent) const {
    printTab(indent);
    std::println("ElseIf:");

    printTab(indent + 1);
    std::println("Conditional:");
    conditional_->print(indent + 2);

    printTab(indent + 1);
    std::println("Else body:");
    body_->print(indent + 2);
}

void ast::For::print(std::size_t indent) const {
    printTab(indent);
    std::println("For:");

    printTab(indent + 1);
    std::println("Variable:");
    varialbe_->print(indent + 2);

    printTab(indent + 1);
    std::println("RangeGenerator:");
    range_generator_->print(indent + 2);

    printTab(indent + 1);
    std::println("Body:");
    body_->print(indent + 2);
}

void ast::While::print(std::size_t indent) const {
    printTab(indent);
    std::println("While:");

    printTab(indent + 1);
    std::println("Conditional:");
    conditional_->print(indent + 2);

    printTab(indent + 1);
    std::println("Body:");
    body_->print(indent + 2);
}

void ast::Null::print(std::size_t indent) const {
    printTab(indent);
    std::println("Null");
}

#endif  // AST_PRINT_

node_ptr_t ast::makeModule(std::string name, node_list_t statements) {
    return std::make_shared<Module>(std::move(name), std::move(statements));
}

node_ptr_t ast::makeImport(std::string module_name) {
    return std::make_shared<Import>(std::move(module_name));
}

node_ptr_t ast::makeFunction(std::string name, std::vector<std::string> generic_parameters,
                             node_list_t parameters, std::string return_type, node_ptr_t body, bool is_static,
                             bool is_virtual, bool is_return_reference) {
    return std::make_shared<Function>(std::move(name), std::move(generic_parameters), std::move(parameters),
                                      std::move(return_type), std::static_pointer_cast<Scope>(body),
                                      is_static, is_virtual, is_return_reference);
}

node_ptr_t ast::makeVariable(VariableKind kind, std::string name, std::string type) {
    return std::make_shared<Variable>(kind, std::move(name), std::move(type));
}

node_ptr_t ast::makeScope(node_list_t statements) {
    return std::make_shared<Scope>(std::move(statements));
}

node_ptr_t ast::makeBinaryOperator(node_ptr_t left, BinaryOperatorKind kind, node_ptr_t right) {
    return std::make_shared<BinaryOperator>(std::move(left), kind, std::move(right));
}

node_ptr_t ast::makeUnaryOperator(UnaryOperatorKind kind, node_ptr_t operand) {
    return std::make_shared<UnaryOperator>(kind, std::move(operand));
}

node_ptr_t ast::makeBracketOperator(node_ptr_t operand, BracketOperatorKind kind, node_list_t parameters) {
    return std::make_shared<BracketOperator>(std::move(operand), kind, std::move(parameters));
}

node_ptr_t ast::makeMemberAccessOperator(node_ptr_t operand, std::vector<std::string> members) {
    return std::make_shared<MemberAccessOperator>(std::move(operand), std::move(members));
}

node_ptr_t ast::makeNew(std::string type, node_list_t parameters) {
    return std::make_shared<New>(std::move(type), std::move(parameters));
}

node_ptr_t ast::makeThrow(std::string type, node_list_t parameters) {
    return std::make_shared<Throw>(std::move(type), std::move(parameters));
}

node_ptr_t ast::makeReturn(node_ptr_t operation) {
    return std::make_shared<Return>(std::move(operation));
}

node_ptr_t ast::makeName(std::string value) {
    return std::make_shared<Name>(std::move(value));
}

node_ptr_t ast::makeLiteral(LiteralKind kind, std::string value) {
    return std::make_shared<Literal>(kind, std::move(value));
}

node_ptr_t ast::makeClass(std::string name, std::vector<std::string> generic_parameters,
                          node_list_t statements) {
    return std::make_shared<Class>(std::move(name), std::move(generic_parameters), std::move(statements));
}

node_ptr_t ast::makeClassOperator(ClassOperatorKind kind, node_list_t parameters, std::string return_type,
                                  node_ptr_t body, bool is_static, bool is_return_reference) {
    return std::make_shared<ClassOperator>(kind, std::move(parameters), std::move(return_type),
                                           std::static_pointer_cast<Scope>(body), is_static,
                                           is_return_reference);
}

node_ptr_t ast::makeIf(node_ptr_t conditional, node_ptr_t body, node_list_t if_else_conditionals,
                       node_ptr_t else_body) {
    return std::make_shared<If>(std::move(conditional), std::static_pointer_cast<Scope>(body),
                                std::move(if_else_conditionals), std::static_pointer_cast<Scope>(else_body));
}

node_ptr_t ast::makeElseIf(node_ptr_t conditional, node_ptr_t body) {
    return std::make_shared<ElseIf>(std::move(conditional), std::static_pointer_cast<Scope>(body));
}

node_ptr_t ast::makeFor(node_ptr_t varialbe, node_ptr_t range_generator, node_ptr_t body) {
    return std::make_shared<For>(std::static_pointer_cast<Variable>(varialbe), std::move(range_generator),
                                 std::static_pointer_cast<Scope>(body));
}

node_ptr_t ast::makeWhile(node_ptr_t conditional, node_ptr_t body) {
    return std::make_shared<While>(std::move(conditional), std::static_pointer_cast<Scope>(body));
}

node_ptr_t ast::makeNull() {
    return std::make_shared<Null>();
}
