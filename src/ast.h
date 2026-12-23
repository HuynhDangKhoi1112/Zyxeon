
#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>


struct SourceLocation {
    int line = 1;
    int column = 1;
};


struct Node {
    SourceLocation location;

    explicit Node(SourceLocation location = {})
        : location(location) {}

    virtual ~Node() = default;
};

struct Expr : Node {
    using Node::Node;

    virtual ~Expr() = default;
};

using ExprPtr = std::unique_ptr<Expr>;


struct NumberExpr : Expr {
    std::int64_t value;

    explicit NumberExpr(
        std::int64_t value,
        SourceLocation location = {}
    )
        : Expr(location), value(value) {}
};


struct StringExpr : Expr {
    std::string value;

    explicit StringExpr(
        std::string value,
        SourceLocation location = {}
    )
        : Expr(location), value(std::move(value)) {}
};


struct BooleanExpr : Expr {
    bool value;

    explicit BooleanExpr(
        bool value,
        SourceLocation location = {}
    )
        : Expr(location), value(value) {}
};


struct VariableExpr : Expr {
    std::string name;

    explicit VariableExpr(
        std::string name,
        SourceLocation location = {}
    )
        : Expr(location), name(std::move(name)) {}
};


enum class BinaryOp {
    Add,            // +
    Subtract,       // -
    Multiply,       // *
    Divide,         // /
    Modulo,         // %

    Equal,          // ==
    NotEqual,       // !=

    Less,           // <
    LessEqual,      // <=
    Greater,        // >
    GreaterEqual,   // >=

    LogicalAnd,     // &&
    LogicalOr       // ||
};

struct BinaryExpr : Expr {
    ExprPtr left;
    BinaryOp op;
    ExprPtr right;

    BinaryExpr(
        ExprPtr left,
        BinaryOp op,
        ExprPtr right,
        SourceLocation location = {}
    )
        : Expr(location),
          left(std::move(left)),
          op(op),
          right(std::move(right)) {}
};


enum class UnaryOp {
    Positive,       
    Negative,       
    LogicalNot
};


struct UnaryExpr : Expr {
    UnaryOp op;
    ExprPtr operand;

    UnaryExpr(
        UnaryOp op,
        ExprPtr operand,
        SourceLocation location = {}
    )
        : Expr(location),
          op(op),
          operand(std::move(operand)) {}
};


struct Stmt : Node {
    using Node::Node;

    virtual ~Stmt() = default;
};

using StmtPtr = std::unique_ptr<Stmt>;


struct LetDecl : Stmt {
    std::string name;
    ExprPtr initializer;

    LetDecl(
        std::string name,
        ExprPtr initializer,
        SourceLocation location = {}
    )
        : Stmt(location),
          name(std::move(name)),
          initializer(std::move(initializer)) {}
};

struct OutStmt : Stmt {
    ExprPtr expression;

    explicit OutStmt(
        ExprPtr expression,
        SourceLocation location = {}
    )
        : Stmt(location),
          expression(std::move(expression)) {}
};

struct ExprStmt : Stmt {
    ExprPtr expression;

    explicit ExprStmt(
        ExprPtr expression,
        SourceLocation location = {}
    )
        : Stmt(location),
          expression(std::move(expression)) {}
};


struct BlockStmt : Stmt {
    std::vector<StmtPtr> statements;

    explicit BlockStmt(
        SourceLocation location = {}
    )
        : Stmt(location) {}
};

struct IfStmt : Stmt {
    ExprPtr condition;

    StmtPtr thenBranch;
    StmtPtr elseBranch;

    IfStmt(
        ExprPtr condition,
        StmtPtr thenBranch,
        StmtPtr elseBranch = nullptr,
        SourceLocation location = {}
    )
        : Stmt(location),
          condition(std::move(condition)),
          thenBranch(std::move(thenBranch)),
          elseBranch(std::move(elseBranch)) {}
};


struct WhileStmt : Stmt {
    ExprPtr condition;
    StmtPtr body;

    WhileStmt(
        ExprPtr condition,
        StmtPtr body,
        SourceLocation location = {}
    )
        : Stmt(location),
          condition(std::move(condition)),
          body(std::move(body)) {}
};


struct Program : Node {
    std::vector<StmtPtr> statements;

    Program() = default;

    explicit Program(
        std::vector<StmtPtr> statements,
        SourceLocation location = {}
    )
        : Node(location),
          statements(std::move(statements)) {}
};
