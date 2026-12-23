#include <iostream>
#include "lexer.h"

const char* src = R"(
let a = 123
out a
)";

int main() {
    auto tokens = tokenize(src);
    for (const Token& token : tokens) {
        std::cout << token << '\n';
    }
    return 0;
}
