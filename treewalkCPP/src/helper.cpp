#include "helper.hpp"
#include <ostream>
void helper::report(int line, string where, string message) {
  cerr << "[line " + to_string(line) + "] Error" + where + ": " + message;
  had_error = true;
} 
void helper::error(int line, string message) { report(line, "", message); }
void helper::run(string line) {
  Scanner::Scanner sc(line);
  vector<Scanner::Token> tokens = sc.scan_tokens();
  for (auto t : tokens) {
    cout << t << endl;
  }
}
void helper::run_file(string path) {
  ifstream ifs(path);
  stringstream buffer;
  buffer << ifs.rdbuf();
  run(buffer.str());
  if (had_error)
    exit(65);
}
void helper::run_prompt() {
  std::string line;
  while (true) {
    cout << "> ";
    getline(cin, line);
    if (line == "")
      break;
    run(line);
    had_error = false;
  }
}
