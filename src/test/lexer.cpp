#include "../lexer.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
void expect_tokens(const string& source, const vector<Token>& expected) {
    const vector<Token> actual = lex(source);
    if (actual.size() != expected.size()) {
        throw runtime_error("Unexpected number of tokens");
    }
    for (size_t i = 0; i < expected.size(); ++i) {
        if (actual[i].kind != expected[i].kind ||
            actual[i].lexeme != expected[i].lexeme ||
            actual[i].line != expected[i].line) {
            throw runtime_error("Unexpected token at index " + to_string(i));
        }
    }
}
void expect_lex_error(const string& source, const string& expected) {
    try {
        (void)lex(source);
    } catch (const runtime_error& error) {
        if (error.what() != expected) {
            throw runtime_error("Unexpected lexical error: " + string(error.what()));
        }
        return;
    }
    throw runtime_error("Expected a lexical error");
}
void test_normal_tokenization() {
    expect_tokens("let count = 42\nout count", {
        {TokenKind::KwLet, "let", 1},
        {TokenKind::Ident, "count", 1},
        {TokenKind::Assign, "=", 1},
        {TokenKind::Number, "42", 1},
        {TokenKind::KwOut, "out", 2},
        {TokenKind::Ident, "count", 2},
        {TokenKind::Eof, "", 2},
    });
}
void test_keyword_boundaries_and_identifiers() {
    expect_tokens("letx letter out2 _value name_2 007", {
        {TokenKind::Ident, "letx", 1},
        {TokenKind::Ident, "letter", 1},
        {TokenKind::Ident, "out2", 1},
        {TokenKind::Ident, "_value", 1},
        {TokenKind::Ident, "name_2", 1},
        {TokenKind::Number, "007", 1},
        {TokenKind::Eof, "", 1},
    });
}
void test_whitespace_and_eof_line() {
    expect_tokens(" \t\r\nlet\n\n", {
        {TokenKind::KwLet, "let", 2},
        {TokenKind::Eof, "", 4},
    });
}
void test_empty_input() {
    expect_tokens("", {
        {TokenKind::Eof, "", 1},
    });
}
void test_unexpected_character_reports_line() {
    expect_lex_error("let ok = 1\n@", "Lexical error at line 2: unexpected character '@'");
}
int main() {
    try {
        test_normal_tokenization();
        test_keyword_boundaries_and_identifiers();
        test_whitespace_and_eof_line();
        test_empty_input();
        test_unexpected_character_reports_line();
    } catch (const exception& error) {
        cerr << "Lexer test failed: " << error.what() << '\n';
        return 1;
    }
    cout << "Lexer tests passed\n";
    return 0;
}
