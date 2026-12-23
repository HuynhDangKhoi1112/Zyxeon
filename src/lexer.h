#pragma once

#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>
#include <stdexcept>

using namespace std;

enum class TokenKind {
    KwLet,
    KwOut,
    Ident,
    Number,
    Assign,
    Eof
};

struct Token {
    TokenKind kind;
    string lexeme;
    int line;
};

struct Rule {
    TokenKind kind;
    regex pattern;
};

const vector<Rule> rules = {
        {TokenKind::KwLet,    regex(R"(^let\b)")},
        {TokenKind::KwOut,    regex(R"(^out\b)")},
        {TokenKind::Ident,  regex(R"(^[A-Za-z_][A-Za-z0-9_]*)")},
        {TokenKind::Number, regex(R"(^[0-9]+)")},
        {TokenKind::Assign, regex(R"(^=)")},
};

const char* token_name(TokenKind k) {
    switch (k) {
        case TokenKind::KwLet:    return "KwLet";
        case TokenKind::KwOut:    return "KwOut";
        case TokenKind::Ident:  return "Ident";
        case TokenKind::Number: return "Number";
        case TokenKind::Assign: return "Assign";
        case TokenKind::Eof:    return "Eof";
    }
    return "Unknown";
}

vector<Token> lex(string_view src) {
    vector<Token> tokens;
    size_t pos = 0;
    int line = 1;

    while (pos < src.size()) {
        char c = src[pos];
        if (c == ' ' || c == '\t' || c == '\r') {
            ++pos;
            continue;
        }
        if (c == '\n') {
            ++pos;
            ++line;
            continue;
        }

        string slice(src.substr(pos));
        bool matched = false;

        for (const auto& rule : rules) {
            smatch m;
            if (regex_search(slice, m, rule.pattern)) {
                string lexeme = m.str(0);
                tokens.push_back({rule.kind, lexeme, line});
                pos += lexeme.size();
                matched = true;
                break;
            }
        }

        if (!matched) {
            throw runtime_error(
                "Lexical error at line " + to_string(line) +
                ": unexpected character '" + string(1, c) + "'"
            );
        }
    }

    tokens.push_back({TokenKind::Eof, "", line});
    return tokens;
}


