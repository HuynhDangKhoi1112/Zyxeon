#pragma once

#include "ast.h"

#include <sstream>
#include <utility>

class Parser {
public:
    explicit Parser(std::vector<Token> tokens)
        : tokens_(std::move(tokens)) {}

    ParentNode& parse() {
        AST_tree.children.clear();

        while (!at_end()) {
            if (match(TokenKind::EOL)) {
                continue;
            }

            AST_tree.push_child(parse_statement());
            expect_line_end();
        }

        return AST_tree;
    }

    ParentNode AST_tree;

private:
    std::vector<Token> tokens_;
    std::size_t current_ = 0;

    bool at_end() const {
        return current_ >= tokens_.size();
    }

    const Token* peek() const {
        if (at_end()) {
            return nullptr;
        }
        return &tokens_[current_];
    }

    const Token& advance() {
        return tokens_[current_++];
    }

    bool match(TokenKind kind) {
        if (peek() == nullptr || peek()->kind != kind) {
            return false;
        }
        advance();
        return true;
    }

    const Token& expect(TokenKind kind) {
        const Token* token = peek();
        if (token == nullptr || token->kind != kind) {
            fail(std::string("expected ") + token_name(kind));
        }
        return advance();
    }

    void expect_line_end() {
        if (!at_end() && !match(TokenKind::EOL)) {
            fail("expected end of line after statement");
        }
    }

    std::unique_ptr<Node> parse_statement() {
        const Token* token = peek();
        if (token == nullptr) {
            fail("expected a statement");
        }

        if (token->kind == TokenKind::LET) {
            return parse_let_statement();
        }
        if (token->kind == TokenKind::OUT) {
            return parse_out_statement();
        }

        fail("expected 'let' or 'out'");
    }

    std::unique_ptr<Node> parse_let_statement() {
        expect(TokenKind::LET);
        const Token& name = expect(TokenKind::IDENT);
        expect(TokenKind::ASSIGN);
        auto statement = std::make_unique<LetStmt>();
        statement->ident = std::make_unique<IdentNode>(
            std::get<std::string>(name.value));
        const Token* value = peek();
        if (value == nullptr) {
            fail("expected an identifier or integer after '='");
        }
        if (value->kind == TokenKind::NUM_VALUE) {
            const std::uint32_t number = std::get<std::uint32_t>(advance().value);
            statement->value = std::make_unique<ValueNode>(number);
        } else if (value->kind == TokenKind::IDENT) {
            const std::string source = std::get<std::string>(advance().value);
            statement->value = std::make_unique<IdentNode>(source);
        } else {
            fail("expected an identifier or integer after '='");
        }
        return statement;
    }

    std::unique_ptr<Node> parse_out_statement() {
        expect(TokenKind::OUT);
        const Token* value = peek();

        if (value == nullptr) {
            fail("expected an identifier or integer after 'out'");
        }

        if (value->kind == TokenKind::IDENT) {
            const std::string name = std::get<std::string>(advance().value);
            return std::make_unique<OutStmt>(name);
        }

        if (value->kind == TokenKind::NUM_VALUE) {
            const std::uint32_t number = std::get<std::uint32_t>(advance().value);
            return std::make_unique<OutStmt>(number);
        }

        fail("expected an identifier or integer after 'out'");
    }

    [[noreturn]] void fail(const std::string& message) const {
        std::ostringstream error;
        const Token* token = peek();

        if (token == nullptr) {
            error << "parse error at end of input: " << message;
        } else {
            error << "parse error at " << token->line << ':' << token->column
                  << ": " << message << "; got " << token_name(token->kind);

            if (const auto* text = std::get_if<std::string>(&token->value)) {
                error << " '" << *text << '\'';
            } else if (const auto* number = std::get_if<std::uint32_t>(&token->value)) {
                error << ' ' << *number;
            }
        }

        throw std::runtime_error(error.str());
    }

    static const char* token_name(TokenKind kind) {
        switch (kind) {
            case TokenKind::LET: return "'let'";
            case TokenKind::IDENT: return "identifier";
            case TokenKind::ASSIGN: return "'='";
            case TokenKind::NUM_VALUE: return "integer";
            case TokenKind::OUT: return "'out'";
            case TokenKind::EOL: return "end of line";
        }
        return "token";
    }
};
