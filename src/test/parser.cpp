#include "../parser.h"

#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

void expect_parse_success(const string& source) {
    Parser parser(lex(source));
    parser.parse();
}

void expect_parse_error(const string& source, const string& expected) {
    try {
        Parser parser(lex(source));
        parser.parse();
    } catch (const runtime_error& error) {
        if (error.what() != expected) {
            throw runtime_error("Unexpected parser error: " + string(error.what()));
        }
        return;
    }

    throw runtime_error("Expected a parser error");
}

void test_empty_input() {
    expect_parse_success("");
}

void test_valid_statements() {
    expect_parse_success("let count = 42\nout count\nout 0");
}

void test_unknown_statement() {
    expect_parse_error("value", "Line 1: Unknown statement");
}

void test_incomplete_let_statement() {
    expect_parse_error("let count =", "Line 1: Incomplete statement");
}

void test_wrong_let_token() {
    expect_parse_error("let 10 = 2", "Line 1: Expected Ident, got Number");
}

void test_out_requires_value_on_same_line() {
    expect_parse_error("out\nvalue", "Line 1: Expected variable or number after out");
}

void test_out_rejects_unsupported_value() {
    expect_parse_error("out =", "Line 1: Expected variable or number after out");
}

void test_rejects_extra_token_on_statement_line() {
    expect_parse_error("out value extra", "Line 1: Unexpected token 'extra'");
}

int main() {
    try {
        test_empty_input();
        test_valid_statements();
        test_unknown_statement();
        test_incomplete_let_statement();
        test_wrong_let_token();
        test_out_requires_value_on_same_line();
        test_out_rejects_unsupported_value();
        test_rejects_extra_token_on_statement_line();
    } catch (const exception& error) {
        cerr << "Parser test failed: " << error.what() << '\n';
        return 1;
    }

    cout << "Parser tests passed\n";
    return 0;
}
