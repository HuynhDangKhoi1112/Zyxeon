#include <iostream>
#include "lexer.h"
#include "parser.h"

const char* src = R"(
let b = 1000
let a = b
out a
)";

int main() {
    std::cout << "Lexer:\n";

    auto tokens = tokenize(src);
    
    for (const Token& token : tokens) {
        std::cout << token << " ";
        if (token.kind == TokenKind::EOL) {
            std::cout << '\n';
        }
    }

    std::cout << "AST Tree:\n";

    Parser parser(tokens);
    ParentNode& program_ast = parser.parse();
    print_ast(program_ast);

    return 0;
}
