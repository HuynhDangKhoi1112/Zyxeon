#pragma once

#include "ast.h"

#include <cstdint>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>

class SemanticAnalysis {
public:
    // Variables are evaluated in source order and store their uint32_t value.
    std::unordered_map<std::string, std::uint32_t> IdentMap;
    const ParentNode& node;

    explicit SemanticAnalysis(const ParentNode& node) : node(node) {}

    void analysis() {
        IdentMap.clear();

        for (const auto& child : node.children) {
            if (!child) {
                throw std::runtime_error("The program contains an empty statement node.");
            }

            if (const auto* let = dynamic_cast<const LetStmt*>(child.get())) {
                analyze_let(*let);
            } else if (const auto* out = dynamic_cast<const OutStmt*>(child.get())) {
                analyze_out(*out);
            } else {
                throw std::runtime_error("The program contains a statement the semantic analyzer cannot process.");
            }
        }
    }

private:
    std::uint32_t resolve(const IdentNode& ident) const {
        const auto found = IdentMap.find(ident.ident);
        if (found == IdentMap.end()) {
            throw std::runtime_error("Variable '" + ident.ident + "' is used before it is declared.");
        }
        return found->second;
    }

    void analyze_let(const LetStmt& let) {
        if (!let.ident) {
            throw std::runtime_error("A 'let' statement is missing the variable name.");
        }

        const std::string& name = let.ident->ident;
        if (IdentMap.find(name) != IdentMap.end()) {
            throw std::runtime_error("Variable '" + name + "' has already been declared.");
        }

        const std::uint32_t value = std::visit([this](const auto& expression) -> std::uint32_t {
            using Expression = std::decay_t<decltype(expression)>;
            if (!expression) {
                throw std::runtime_error("A 'let' statement is missing its value.");
            }
            if constexpr (std::is_same_v<Expression, std::unique_ptr<ValueNode>>) {
                return std::get<std::uint32_t>(expression->value);
            } else {
                return resolve(*expression);
            }
        }, let.value);

        IdentMap.emplace(name, value);
    }

    void analyze_out(const OutStmt& out) const {
        std::visit([this](const auto& expression) {
            using Expression = std::decay_t<decltype(expression)>;
            if constexpr (std::is_same_v<Expression, IdentNode>) {
                (void)resolve(expression);
            }
        }, out.value);
    }
};
