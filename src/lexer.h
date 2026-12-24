#pragma once

#include <vector>
#include <variant>
#include <regex>
#include <string>
#include <string_view>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <ostream>

enum class TokenKind {
    LET, IDENT, ASSIGN, NUM_VALUE, OUT, EOL
};

using TokenValue = std::variant<std::string, std::uint32_t, std::monostate>;

struct Token {
    TokenKind kind;
    TokenValue value;
    int line;
    int column;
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
    } else if (const auto* number = std::get_if<std::uint32_t>(&token.value)) {
        out << '(' << *number << ')';
    }

    out << " @" << token.line << ':' << token.column;

    return out;
}

inline std::vector<Token> tokenize(std::string_view src) {
    // Identify and interger regex
    static const std::regex identifierPattern(R"([A-Za-z_][A-Za-z0-9_]*)");
    static const std::regex integerPattern(R"([0-9]+)");

    std::vector<Token> tokens;
    std::size_t pos = 0;
    int line = 1;
    int column = 1;

    while (pos < src.size()) {
        const char ch = src[pos];

        // Spaces and tabs separate tokens; line endings are meaningful.
        if (ch == ' ' || ch == '\t' || ch == '\f' || ch == '\v') {
            ++pos;
            ++column;
            continue;
        }
        if (ch == '\r' || ch == '\n') {
            const int tokenLine = line;
            const int tokenColumn = column;
            if (ch == '\r' && pos + 1 < src.size() && src[pos + 1] == '\n') {
                pos += 2;
            } else {
                ++pos;
            }
            tokens.push_back({TokenKind::EOL, std::monostate{}, tokenLine, tokenColumn});
            ++line;
            column = 1;
            continue;
        }
        const int tokenLine = line;
        const int tokenColumn = column;
        if (ch == '=') {
            tokens.push_back({TokenKind::ASSIGN, std::monostate{}, tokenLine, tokenColumn});
            ++pos;
            ++column;
            continue;
        }

        const std::string remaining(src.substr(pos));
        std::smatch match;
        if (std::regex_search(remaining, match, integerPattern,
                              std::regex_constants::match_continuous)) {
            try {
                const unsigned long long number = std::stoull(match.str());
                if (number > std::numeric_limits<std::uint32_t>::max()) {
                    throw std::out_of_range("integer literal is out of range");
                }
                tokens.push_back({TokenKind::NUM_VALUE, static_cast<std::uint32_t>(number), tokenLine, tokenColumn});
            } catch (const std::out_of_range&) {
                throw std::runtime_error("integer literal is out of range at " +
                                         std::to_string(tokenLine) + ':' + std::to_string(tokenColumn));
            }
            const auto length = static_cast<std::size_t>(match.length());
            pos += length;
            column += static_cast<int>(length);
            continue;
        }
        if (std::regex_search(remaining, match, identifierPattern,
                              std::regex_constants::match_continuous)) {
            const std::string word = match.str();
            if (word == "let") {
                tokens.push_back({TokenKind::LET, std::monostate{}, tokenLine, tokenColumn});
            } else if (word == "out") {
                tokens.push_back({TokenKind::OUT, std::monostate{}, tokenLine, tokenColumn});
            } else {
                tokens.push_back({TokenKind::IDENT, word, tokenLine, tokenColumn});
            }
            const auto length = static_cast<std::size_t>(match.length());
            pos += length;
            column += static_cast<int>(length);
            continue;
        }

        throw std::runtime_error("unexpected character at " + std::to_string(line) + ':' +
                                 std::to_string(column) + ": '" + ch + "'");
    }

    return tokens;
}
