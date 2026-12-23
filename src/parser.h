#pragma once

#include "lexer.h"
#include "ast.h"

#include <vector>
#include <string>
#include <stdexcept>
#include <memory>
#include <utility>

using namespace std;

class Parser {
private:
    const vector<Token>& tokens;
    size_t pos = 0;

    const Token& peek() const {
        if (pos >= tokens.size()) {
            throw runtime_error("Unexpected end of tokens");
        }

        return tokens[pos];
    }

    bool check(TokenKind kind) const {
        return peek().kind == kind;
    }

    Token consume(TokenKind expected) {
        const Token& token = peek();

        if (token.kind != expected) {
            throw runtime_error(
                "Line " + to_string(token.line) +
                ": Expected " + token_name(expected) +
                ", got " + token_name(token.kind)
            );
        }

        return tokens[pos++];
    }

    Token consumeOnLine(TokenKind expected, int line) {
        const Token& token = peek();

        if (token.kind == TokenKind::Eof ||
            token.line != line) {
            throw runtime_error(
                "Line " + to_string(line) +
                ": Incomplete statement"
            );
        }

        return consume(expected);
    }
    ExprPtr parseExpression(int line) {
        const Token& token = peek();

        if (token.kind == TokenKind::Eof ||
            token.line != line) {
            throw runtime_error(
                "Line " + to_string(line) +
                ": Expected expression"
            );
        }

        if (check(TokenKind::Number)) {
            Token number = consume(TokenKind::Number);

            return make_unique<NumberExpr>(
                stoll(number.lexeme),
                SourceLocation{line, 1}
            );
        }

        if (check(TokenKind::Ident)) {
            Token identifier = consume(TokenKind::Ident);

            return make_unique<VariableExpr>(
                identifier.lexeme,
                SourceLocation{line, 1}
            );
        }

        throw runtime_error(
            "Line " + to_string(line) +
            ": Expected number or variable"
        );
    }

    unique_ptr<Stmt> parseLet(int line) {
        consume(TokenKind::KwLet);

        Token name = consumeOnLine(
            TokenKind::Ident, line
        );

        consumeOnLine(
            TokenKind::Assign, line
        );

        ExprPtr initializer = parseExpression(line);

        return make_unique<LetDecl>(
            name.lexeme,
            move(initializer),
            SourceLocation{line, 1}
        );
    }
    unique_ptr<Stmt> parseOut(int line) {
        consume(TokenKind::KwOut);

        ExprPtr expression = parseExpression(line);

        return make_unique<OutStmt>(
            move(expression),
            SourceLocation{line, 1}
        );
    }

    unique_ptr<Stmt> parseStatement() {
        int line = peek().line;

        unique_ptr<Stmt> statement;

        if (check(TokenKind::KwLet)) {
            statement = parseLet(line);
        }
        else if (check(TokenKind::KwOut)) {
            statement = parseOut(line);
        }
        else {
            throw runtime_error(
                "Line " + to_string(line) +
                ": Unknown statement"
            );
        }

        if (peek().kind != TokenKind::Eof &&
            peek().line == line) {
            throw runtime_error(
                "Line " + to_string(line) +
                ": Unexpected token '" +
                peek().lexeme + "'"
            );
        }

        return statement;
    }


public:

    explicit Parser(const vector<Token>& tokens)
        : tokens(tokens) {

        if (tokens.empty() ||
            tokens.back().kind != TokenKind::Eof) {
            throw runtime_error(
                "Token stream must end with Eof"
            );
        }
    }
    Program parseProgram() {
        Program program;

        while (!check(TokenKind::Eof)) {
            program.statements.push_back(
                parseStatement()
            );
        }

        return program;
    }
};
