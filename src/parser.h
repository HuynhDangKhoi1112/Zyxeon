
#pragma once

#include "lexer.h"

#include <vector>
#include <string>
#include <stdexcept>

using namespace std;

class Parser {
private:
    vector<Token> tokens;
    size_t pos = 0;

    const Token& peek() const {
        return tokens[pos];
    }


    bool check(TokenKind kind) const {
        return peek().kind == kind;
    }


    Token consume(TokenKind expected) {
        if (pos >= tokens.size()) {
            throw runtime_error("Unexpected end of tokens");
        }

        if (tokens[pos].kind != expected) {
            throw runtime_error(
                "Line " + to_string(tokens[pos].line) +
                ": Expected " + token_name(expected) +
                ", got " + token_name(tokens[pos].kind)
            );
        }

        return tokens[pos++];
    }

    void parseLet(int line) {
        consume(TokenKind::KwLet);

        consumeOnLine(TokenKind::Ident, line);
        consumeOnLine(TokenKind::Assign, line);
        consumeOnLine(TokenKind::Number, line);
    }

    void parseOut(int line) {
        consume(TokenKind::KwOut);

        if (pos >= tokens.size() ||
            tokens[pos].kind == TokenKind::Eof ||
            tokens[pos].line != line) {
            throw runtime_error(
                "Line " + to_string(line) +
                ": Expected variable or number after out"
            );
        }

        if (check(TokenKind::Ident)) {
            consume(TokenKind::Ident);
        }
        else if (check(TokenKind::Number)) {
            consume(TokenKind::Number);
        }
        else {
            throw runtime_error(
                "Line " + to_string(line) +
                ": Expected variable or number after out"
            );
        }
    }

    Token consumeOnLine(TokenKind expected, int line) {
        if (pos >= tokens.size() ||
            tokens[pos].line != line) {
            throw runtime_error(
                "Line " + to_string(line) +
                ": Incomplete statement"
            );
        }

        return consume(expected);
    }

public:
    Parser(const vector<Token>& tokens) {
        this->tokens = tokens;
    }


    void parse() {
        while (!check(TokenKind::Eof)) {
            int line = peek().line;

            if (check(TokenKind::KwLet)) {
                parseLet(line);
            }
            else if (check(TokenKind::KwOut)) {
                parseOut(line);
            }
            else {
                throw runtime_error(
                    "Line " + to_string(line) +
                    ": Unknown statement"
                );
            }


            if (!check(TokenKind::Eof) &&
                peek().line == line) {
                throw runtime_error(
                    "Line " + to_string(line) +
                    ": Unexpected token '" +
                    peek().lexeme + "'"
                );
            }
        }
    }
};
