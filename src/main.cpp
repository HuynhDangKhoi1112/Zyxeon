#include <iostream>
#include "parser.h"
#include "semantic_analysis.h"

const char* src = R"(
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

    SemanticAnalysis semantic_analysis(program_ast);
    try {
        semantic_analysis.analysis();
        std::cout << "Semantic analysis passed.\n";
    } catch (const std::runtime_error& error) {
        std::cerr << "Semantic analysis failed: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
