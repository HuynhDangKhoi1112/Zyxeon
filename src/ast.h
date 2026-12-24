#pragma once

#include "lexer.h"
#include <iostream>
#include <memory>
#include <ostream>
#include <utility>

class Node {
public:
    virtual ~Node() = default;
};

class ParentNode : public Node {
public:
    std::vector<std::unique_ptr<Node>> children;

    void push_child(std::unique_ptr<Node> node) {
        children.push_back(std::move(node));
    }
};

class ValueNode : public Node {
public:
    std::variant<std::uint32_t> value; // Use std::variant because there will be more than a type

    explicit ValueNode(std::variant<std::uint32_t> value) : value(value) {}
};

class IdentNode : public Node {
public:
    std::string ident;

    explicit IdentNode(std::string ident) : ident(ident){}
};

class LetStmt : public Node {
public:
    std::unique_ptr<IdentNode> ident;
    std::variant<std::unique_ptr<ValueNode>, std::unique_ptr<IdentNode>> value;
};

class OutStmt : public Node {
public:
    std::variant<ValueNode, IdentNode> value;

    explicit OutStmt(std::uint32_t number)
        : value(std::in_place_type<ValueNode>, std::variant<std::uint32_t>{number}) {}

    explicit OutStmt(std::string ident)
        : value(std::in_place_type<IdentNode>, std::move(ident)) {}
};

inline void print_ast_node(const Node& node, std::ostream& out, std::size_t depth = 0) {
    const std::string indent(depth * 2, ' ');

    if (const auto* parent = dynamic_cast<const ParentNode*>(&node)) {
        out << indent << "Program\n";
        for (const auto& child : parent->children) {
            if (child) {
                print_ast_node(*child, out, depth + 1);
            } else {
                out << std::string((depth + 1) * 2, ' ') << "<null>\n";
            }
        }
    } else if (const auto* stmt = dynamic_cast<const LetStmt*>(&node)) {
        out << indent << "LetStmt\n";
        if (stmt->ident) print_ast_node(*stmt->ident, out, depth + 1);
        else out << std::string((depth + 1) * 2, ' ') << "<null identifier>\n";
        std::visit([&](const auto& value) {
            if (value) print_ast_node(*value, out, depth + 1);
            else out << std::string((depth + 1) * 2, ' ') << "<null value>\n";
        }, stmt->value);
    } else if (const auto* stmt = dynamic_cast<const OutStmt*>(&node)) {
        out << indent << "OutStmt\n";
        std::visit([&](const auto& value) { print_ast_node(value, out, depth + 1); }, stmt->value);
    } else if (const auto* value = dynamic_cast<const ValueNode*>(&node)) {
        out << indent << "Value(" << std::get<std::uint32_t>(value->value) << ")\n";
    } else if (const auto* ident = dynamic_cast<const IdentNode*>(&node)) {
        out << indent << "Identifier(" << ident->ident << ")\n";
    } else {
        out << indent << "<unknown node>\n";
    }
}

inline void print_ast(const Node& root, std::ostream& out = std::cout) {
    print_ast_node(root, out);
}

