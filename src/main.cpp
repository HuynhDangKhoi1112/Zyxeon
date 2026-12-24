#include <iostream>
#include <fstream>
#include "parser.h"
#include "semantic_analysis.h"
#include "llvm_backend.h"

const char* src = R"(
let b = 1000
let a = b
out a
out b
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

    try {
        LLVMBackend backend(program_ast);
        const std::string ir = backend.generate_ir();
        std::ofstream output("output.ll");
        if (!output) {
            std::cerr << "Could not open output.ll for writing.\n";
            return 1;
        }
        output << ir;
        std::cout << "LLVM IR written to output.ll.\n";
    } catch (const std::runtime_error& error) {
        std::cerr << "LLVM backend failed: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
