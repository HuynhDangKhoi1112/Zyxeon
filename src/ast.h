#pragma once

#include "lexer.h"
#include <memory>

class Node {
public:
    virtual ~Node() = default;
};

class ValueNode : public Node {
public:
    std::variant<int> value; // Use std::variant because there will be more than a type

    explicit ValueNode(std::variant<int> value) : value(value) {}
};

class IdentNode : public Node {
public:
    std::string ident;

    explicit IdentNode(std::string ident) : ident(ident){}
};

class LetStmt : public Node {
    std::unique_ptr<IdentNode> ident;
    std::unique_ptr<ValueNode> value;
};

class OutStmt : public Node {
    std::variant<ValueNode, IdentNode> value;
};
