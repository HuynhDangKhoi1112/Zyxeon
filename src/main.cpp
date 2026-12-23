
#include "lexer.h"
#include "parser.h"
#include "ast.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <exception>

using namespace std;

void printExpr(const Expr* expr, const string& indent) {

    if (auto number = dynamic_cast<const NumberExpr*>(expr)) {
        cout << indent << "NumberExpr: "
             << number->value << '\n';
    }
    else if (auto variable = dynamic_cast<const VariableExpr*>(expr)) {
        cout << indent << "VariableExpr: "
             << variable->name << '\n';
    }
    else if (auto str = dynamic_cast<const StringExpr*>(expr)) {
        cout << indent << "StringExpr: \""
             << str->value << "\"\n";
    }
    else if (auto boolean = dynamic_cast<const BooleanExpr*>(expr)) {
        cout << indent << "BooleanExpr: "
             << (boolean->value ? "true" : "false") << '\n';
    }
    else {
        cout << indent << "Unknown expression\n";
    }
}


void printStmt(const Stmt* stmt, const string& indent) {

    if (auto let = dynamic_cast<const LetDecl*>(stmt)) {

        cout << indent << "LetDecl\n";
        cout << indent << "  Name: "
             << let->name << '\n';

        cout << indent << "  Initializer:\n";

        printExpr(
            let->initializer.get(),
            indent + "    "
        );
    }
    else if (auto out = dynamic_cast<const OutStmt*>(stmt)) {

        cout << indent << "OutStmt\n";

        printExpr(
            out->expression.get(),
            indent + "  "
        );
    }
    else {
        cout << indent << "Unknown statement\n";
    }
}

void printAST(const Program& program) {

    cout << "Program\n";

    for (const auto& stmt : program.statements) {
        printStmt(stmt.get(), "  ");
    }
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        cerr << "Usage: " << argv[0]
             << " <main.zyx>\n";

        return 1;
    }

    ifstream in(argv[1], ios::binary);

    if (!in) {
        cerr << "Cannot open file: "
             << argv[1] << '\n';

        return 1;
    }

    ostringstream buffer;
    buffer << in.rdbuf();

    string source = buffer.str();

    try {
        vector<Token> tokens = lex(source);

        cout << "[Lexer] Success\n";
        Parser parser(tokens);

        Program program = parser.parseProgram();
        cout << "[Parser] Success\n";

        printAST(program);

        cout << "Statements: "
             << program.statements.size() << '\n';

    }
    catch (const exception& e) {

        cerr << "[Compilation Error] "
             << e.what() << '\n';

        return 1;
    }

    return 0;
}
