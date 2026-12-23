#pragma once

#include <vector>
#include <variant>
#include <regex>
#include <string>
#include <string_view>
#include <stdexcept>
#include <ostream>

enum class TokenKind {
    LET, IDENT, ASSIGN, NUM_VALUE, OUT, EOL
};

using TokenValue = std::variant<std::string, int, std::monostate>;

struct Token {
    TokenKind kind;
    TokenValue value;
};

inline std::ostream& operator<<(std::ostream& out, const Token& token) {
    switch (token.kind) {
        case TokenKind::LET:       out << "LET"; break;
        case TokenKind::IDENT:     out << "IDENT"; break;
        case TokenKind::ASSIGN:    out << "ASSIGN"; break;
        case TokenKind::NUM_VALUE: out << "NUM_VALUE"; break;
        case TokenKind::OUT:       out << "OUT"; break;
        case TokenKind::EOL:       out << "EOL"; break;
    }

    if (const auto* text = std::get_if<std::string>(&token.value)) {
        out << '(' << *text << ')';
    } else if (const auto* number = std::get_if<int>(&token.value)) {
        out << '(' << *number << ')';
    }

    return out;
}

inline std::vector<Token> tokenize(std::string_view src) {
    // Match identifier and integer tokens at the current position. Using
    // match_continuous keeps the lexer from silently skipping bad characters.
    static const std::regex identifierPattern(R"([A-Za-z_][A-Za-z0-9_]*)");
    static const std::regex integerPattern(R"([0-9]+)");

    std::vector<Token> tokens;
    std::size_t pos = 0;

    while (pos < src.size()) {
        const char ch = src[pos];

        // Spaces and tabs separate tokens; line endings are meaningful.
        if (ch == ' ' || ch == '\t' || ch == '\f' || ch == '\v') {
            ++pos;
            continue;
        }
        if (ch == '\r' || ch == '\n') {
            if (ch == '\r' && pos + 1 < src.size() && src[pos + 1] == '\n') {
                pos += 2;
            } else {
                ++pos;
            }
            tokens.push_back({TokenKind::EOL, std::monostate{}});
            continue;
        }
        if (ch == '=') {
            tokens.push_back({TokenKind::ASSIGN, std::monostate{}});
            ++pos;
            continue;
        }

        const std::string remaining(src.substr(pos));
        std::smatch match;
        if (std::regex_search(remaining, match, integerPattern,
                              std::regex_constants::match_continuous)) {
            try {
                tokens.push_back({TokenKind::NUM_VALUE, std::stoi(match.str())});
            } catch (const std::out_of_range&) {
                throw std::runtime_error("integer literal is out of range");
            }
            pos += static_cast<std::size_t>(match.length());
            continue;
        }
        if (std::regex_search(remaining, match, identifierPattern,
                              std::regex_constants::match_continuous)) {
            const std::string word = match.str();
            if (word == "let") {
                tokens.push_back({TokenKind::LET, std::monostate{}});
            } else if (word == "out") {
                tokens.push_back({TokenKind::OUT, std::monostate{}});
            } else {
                tokens.push_back({TokenKind::IDENT, word});
            }
            pos += static_cast<std::size_t>(match.length());
            continue;
        }

        throw std::runtime_error("unexpected character at position " +
                                 std::to_string(pos) + ": '" + ch + "'");
    }

    return tokens;
}
