#pragma once

#include <vector>
#include <memory>
#include <string>

namespace ast {
    enum NodeKind {
        MODULE,
        IMPORT,
        FUNCTION,
        VARIABLE,
        SCOPE,
        OPERATOR,
        NEW,
        THROW,
        RETURN,
        NAME,
        LITERAL,
        CLASS,
        CLASS_OPERATOR,
        IF,
        ELSE_IF,
        FOR,
        WHILE,
        NULL_,
    };

    class INode {
    public:
        virtual ~INode() = default;

        virtual NodeKind getNodeKind() const noexcept = 0;

#ifdef AST_PRINT_
        virtual void print(std::size_t indent) const = 0;

    protected:
        static void printTab(std::size_t indent);
#endif
    };

    using node_ptr_t = std::shared_ptr<INode>;
    using node_list_t = std::vector<node_ptr_t>;

    class Module : public INode {
        std::string name_;
        node_list_t statements_;

    public:
        Module(std::string name, node_list_t statements);
        virtual ~Module() = default;

        const std::string& getName() const noexcept;

        const node_list_t& getStatements() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeModule(std::string name, node_list_t statements);

    class Import : public INode {
        std::string module_name_;

    public:
        explicit Import(std::string module_name);
        virtual ~Import() = default;

        const std::string& getModuleName() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeImport(std::string module_name);

    class Scope : public INode {
        node_list_t statements_;

    public:
        explicit Scope(node_list_t statements);
        virtual ~Scope() = default;

        const node_list_t& getStatements() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeScope(node_list_t statements);

    class Function : public INode {
        std::string name_;
        std::vector<std::string> generic_parameters_;
        node_list_t parameters_;
        std::string return_type_;
        std::shared_ptr<Scope> body_;
        bool is_static_;
        bool is_virtual_;
        bool is_return_reference_;

    public:
        Function(std::string name, std::vector<std::string> generic_parameters, node_list_t parameters,
                 std::string return_type, std::shared_ptr<Scope> body, bool is_static, bool is_virtual,
                 bool is_return_reference);
        virtual ~Function() = default;

        const std::string& getName() const noexcept;

        const std::vector<std::string>& getGenericParameters() const noexcept;

        const node_list_t& getParameters() const noexcept;

        const std::string& getReturnType() const noexcept;

        const std::shared_ptr<Scope>& getBody() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeFunction(std::string name, std::vector<std::string> generic_parameters,
                            node_list_t parameters, std::string return_type, node_ptr_t body,
                            bool is_static = false, bool is_virtual = false,
                            bool is_return_reference = false);

    enum VariableKind {
        OBJECT,
        REFERENCE
    };

    class Variable : public INode {
        VariableKind kind_;
        std::string name_, type_;

    public:
        Variable(VariableKind kind, std::string name, std::string type);
        virtual ~Variable() = default;

        VariableKind getKind() const noexcept;

        const std::string& getName() const noexcept;

        const std::string& getType() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeVariable(VariableKind kind, std::string name, std::string type);

    enum OperatorKind {
        BINARY_OPERATOR,
        UNARY_OPERATOR,
        BRACKET_OPERATOR,
        MEMBER_ACCESS_OPERATOR
    };

    class Operator : public INode {
    public:
        virtual ~Operator() = default;

        virtual OperatorKind getOperatorKind() const noexcept = 0;

        NodeKind getNodeKind() const noexcept override;
    };

    enum BinaryOperatorKind {
        ASSIGNMENT,
        PLUS_ASSIGNMENT,
        MINUS_ASSIGNMENT,
        MULTIPLICATION_ASSIGNMENT,
        DIVISION_ASSIGNMENT,
        REMAINDER_ASSIGNMENT,
        BITWISE_AND_ASSIGNMENT,
        BITWISE_OR_ASSIGNMENT,
        BITWISE_XOR_ASSIGNMENT,
        BITWISE_LEFT_ASSIGNMENT,
        BITWISE_RIGHT_ASSIGNMENT,
        LOGICAL_OR,
        LOGICAL_AND,
        BITWISE_OR,
        BITWISE_XOR,
        BITWISE_AND,
        EQUAL,
        NOT_EQUAL,
        LESS,
        LESS_EQUAL,
        GREATER,
        GREATER_EQUAL,
        BITWISE_LEFT,
        BITWISE_RIGHT,
        SUM,
        DIFFERENCE,
        MULTIPLICATION,
        DIVISION,
        REMAINDER,
        MOVE
    };

    class BinaryOperator : public Operator {
        node_ptr_t left_, right_;
        BinaryOperatorKind kind_;

    public:
        BinaryOperator(node_ptr_t left, BinaryOperatorKind kind, node_ptr_t right);
        virtual ~BinaryOperator() = default;

        const node_ptr_t& getLeft() const noexcept;

        const node_ptr_t& getRgiht() const noexcept;

        BinaryOperatorKind getKind() const noexcept;

        OperatorKind getOperatorKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeBinaryOperator(node_ptr_t left, BinaryOperatorKind kind, node_ptr_t right);

    enum UnaryOperatorKind {
        PRE_INCREMENT,
        PRE_DECREMENT,
        PLUS,
        MINUS,
        LOGICAL_NOT,
        BITWISE_NOT,
        POST_INCREMENT,
        POST_DECREMENT
    };

    class UnaryOperator : public Operator {
        UnaryOperatorKind kind_;
        node_ptr_t operand_;

    public:
        UnaryOperator(UnaryOperatorKind kind, node_ptr_t operand);
        virtual ~UnaryOperator() = default;

        UnaryOperatorKind getKind() const noexcept;

        const node_ptr_t& getOperand() const noexcept;

        OperatorKind getOperatorKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeUnaryOperator(UnaryOperatorKind kind, node_ptr_t operand);

    enum BracketOperatorKind {
        CALL,
        SUBSCRIPT
    };

    class BracketOperator : public Operator {
        node_ptr_t operand_;
        BracketOperatorKind kind_;
        node_list_t parameters_;

    public:
        BracketOperator(node_ptr_t operand, BracketOperatorKind kind, node_list_t parameters);
        virtual ~BracketOperator() = default;

        const node_ptr_t& getOperand() const noexcept;

        BracketOperatorKind getKind() const noexcept;

        const node_list_t& getParameters() const noexcept;

        OperatorKind getOperatorKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeBracketOperator(node_ptr_t operand, BracketOperatorKind kind, node_list_t parameters);

    class MemberAccessOperator : public Operator {
        node_ptr_t operand_;
        std::vector<std::string> members_;

    public:
        MemberAccessOperator(node_ptr_t operand, std::vector<std::string> members);
        virtual ~MemberAccessOperator() = default;

        const node_ptr_t& getOperand() const noexcept;

        const std::vector<std::string>& getMembers() const noexcept;

        OperatorKind getOperatorKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeMemberAccessOperator(node_ptr_t operand, std::vector<std::string> members);

    class New : public INode {
        std::string type_;
        node_list_t parameters_;

    public:
        New(std::string type, node_list_t parameters);
        virtual ~New() = default;

        const std::string& getType() const noexcept;

        const node_list_t& getParameters() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeNew(std::string type, node_list_t parameters);

    class Throw : public INode {
        std::string type_;
        node_list_t parameters_;

    public:
        Throw(std::string type, node_list_t parameters);
        virtual ~Throw() = default;

        const std::string& getType() const noexcept;

        const node_list_t& getParameters() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeThrow(std::string type, node_list_t parameters);

    class Return : public INode {
        node_ptr_t operation_;

    public:
        Return(node_ptr_t operation);
        virtual ~Return() = default;

        const node_ptr_t& getOperation() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeReturn(node_ptr_t operation);

    class Name : public INode {
        std::string value_;

    public:
        explicit Name(std::string value);
        virtual ~Name() = default;

        const std::string& getValue() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeName(std::string value);

    enum LiteralKind {
        INT,
        FLOAT,
        STRING,
        CHAR
    };

    class Literal : public INode {
        LiteralKind kind_;
        std::string value_;

    public:
        Literal(LiteralKind kind, std::string value);
        virtual ~Literal() = default;

        LiteralKind getKind() const noexcept;

        const std::string& getValue() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeLiteral(LiteralKind kind, std::string value);

    class Class : public INode {
        std::string name_;
        std::vector<std::string> generic_parameters_;
        node_list_t statements_;

    public:
        Class(std::string name, std::vector<std::string> generic_parameters, node_list_t statements);
        virtual ~Class() = default;

        const std::string& getName() const noexcept;

        const std::vector<std::string>& getGenericParameters() const noexcept;

        const node_list_t& getStatements() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeClass(std::string name, std::vector<std::string> generic_parameters,
                         node_list_t statements);

    enum ClassOperatorKind {
        OP_INCREMENT,
        OP_DECREMENT,
        OP_CALL,
        OP_INDEX,
        OP_MINUS,
        OP_LOGICAL_NOT,
        OP_BITWISE_NOT,
        OP_MULTIPLICATION,
        OP_DIVISION,
        OP_REMAINDER,
        OP_SUM,
        OP_DIFFERENCE,
        OP_BITWISE_LEFT,
        OP_BITWISE_RIGHT,
        OP_LESS,
        OP_GREATER,
        OP_EQUAL,
        OP_NOT_EQUAL,
        OP_BITWISE_AND,
        OP_BITWISE_XOR,
        OP_BITWISE_OR,
        OP_LOGICAL_AND,
        OP_LOGICAL_OR,
        OP_ASSINGMENT
    };

    class ClassOperator : public INode {
        ClassOperatorKind kind_;
        node_list_t parameters_;
        std::string return_type_;
        std::shared_ptr<Scope> body_;
        bool is_static_;
        bool is_return_reference_;

    public:
        ClassOperator(ClassOperatorKind kind, node_list_t parameters, std::string return_type,
                      std::shared_ptr<Scope> body, bool is_static, bool is_return_reference);
        virtual ~ClassOperator() = default;

        ClassOperatorKind getKind() const noexcept;

        const node_list_t& getParameters() const noexcept;

        const std::string& getReturnType() const noexcept;

        const std::shared_ptr<Scope>& getBody() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeClassOperator(ClassOperatorKind kind, node_list_t parameters, std::string return_type,
                                 node_ptr_t body, bool is_static = false, bool is_return_reference = false);

    class If : public INode {
        node_ptr_t conditional_;
        std::shared_ptr<Scope> body_;
        node_list_t else_if_conditionals_;
        std::shared_ptr<Scope> else_body_;

    public:
        If(node_ptr_t conditional, std::shared_ptr<Scope> body, node_list_t else_if_conditionals,
           std::shared_ptr<Scope> else_body);
        virtual ~If() = default;

        const node_ptr_t& getConditional() const noexcept;

        const std::shared_ptr<Scope>& getBody() const noexcept;

        const node_list_t& getElseIfConditionals() const noexcept;

        const std::shared_ptr<Scope>& getElseBody() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeIf(node_ptr_t conditional, node_ptr_t body, node_list_t else_if_conditionals,
                      node_ptr_t else_body);

    class ElseIf : public INode {
        node_ptr_t conditional_;
        std::shared_ptr<Scope> body_;

    public:
        ElseIf(node_ptr_t conditional, std::shared_ptr<Scope> body);
        virtual ~ElseIf() = default;

        const node_ptr_t& getConditional() const noexcept;

        const std::shared_ptr<Scope>& getBody() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeElseIf(node_ptr_t conditional, node_ptr_t body);

    class For : public INode {
        std::shared_ptr<Variable> varialbe_;
        node_ptr_t range_generator_;
        std::shared_ptr<Scope> body_;

    public:
        For(std::shared_ptr<Variable> varialbe, node_ptr_t range_generator, std::shared_ptr<Scope> body);
        virtual ~For() = default;

        const std::shared_ptr<Variable>& getVariable() const noexcept;

        const node_ptr_t& getRangeGenerator() const noexcept;

        const std::shared_ptr<Scope>& getBody() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeFor(node_ptr_t varialbe, node_ptr_t range_generator, node_ptr_t body);

    class While : public INode {
        node_ptr_t conditional_;
        std::shared_ptr<Scope> body_;

    public:
        While(node_ptr_t conditional, std::shared_ptr<Scope> body);
        virtual ~While() = default;

        const node_ptr_t& getConditional() const noexcept;

        const std::shared_ptr<Scope>& getBody() const noexcept;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeWhile(node_ptr_t conditional, node_ptr_t body);

    class Null : public INode {
    public:
        Null() = default;
        virtual ~Null() = default;

        NodeKind getNodeKind() const noexcept override;

#ifdef AST_PRINT_
        void print(std::size_t indent) const override;
#endif
    };

    node_ptr_t makeNull();
}  // namespace ast
