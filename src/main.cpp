#include "lexer.h"
#include "parser.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
  if (argc < 2) {
    cerr << "Usage: " << argv[0] << " <main.zyx>\n";
    return 1;
  }

  ifstream in(argv[1], ios::binary);

  if (!in) {
    cerr << "Cannot open file: " << argv[1] << "\n";
    return 1;
  }

  ostringstream buf;
  buf << in.rdbuf();

  string source = buf.str();

  try {
    vector<Token> tokens = lex(source);

    Parser parser(tokens);
    parser.parse();

    cout << "Syntax is valid\n";
  }
  catch (const exception& e) {
    cerr << "Syntax error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}