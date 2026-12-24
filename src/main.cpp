#include <iostream>
#include "lexer.h"

const char* src = R"(
let a = 123
out a
)";

int main() {
    auto tokens = tokenize(src);
    for (const Token& token : tokens) {
        std::cout << token << " ";
        if (token.kind == TokenKind::EOL) {
            std::cout << '\n';
        }
    }
    return 0;
}
