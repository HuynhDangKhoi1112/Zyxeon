#pragma once

#include "ast.h"
#include <unordered_map>
#include <cstdint>

class Parser {
private:
    std::vector<Token> tokens;

    size_t current = 0;

    std::unordered_map<TokenKind, std::vector<uint8_t>> RuleMap = {
        { TokenKind::LET, {0} },
        { TokenKind::OUT, {1, 2} },
    };

    std::vector<std::vector<TokenKind>> RuleTable = {
        { TokenKind::LET, TokenKind::IDENT, TokenKind::ASSIGN, TokenKind::NUM_VALUE },
        { TokenKind::OUT, TokenKind::IDENT },
        { TokenKind::OUT, TokenKind::NUM_VALUE },
    };

public:
    explicit Parser(std::vector<Token> tokens) : tokens(tokens) {}

    const Token& peek() const {
        return tokens[current];
    }

    const Token& advance() {
        current++;
        return tokens[current];
    }

    
};