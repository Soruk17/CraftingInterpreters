#ifndef HELPER
#define HELPER
#include <iostream>
#include <fstream>
#include <sstream>
#include "scanner.hpp"
namespace helper {
using namespace std;
static bool had_error = false;
void report(int line, string where, string message); /* {
  cerr << "[line " + to_string(line) + "] Error" + where + ": " + message;
  had_error = true;
} */
void error(int line, string message);// { report(line, "", message); }
void run(string line); /* {
  Scanner sc(line);
  vector<Scanner::Token> tokens = sc.scan_tokens();
  for (auto t : tokens) {
    cout << t;
  }
} */
void run_file(string path); /* {
  ifstream ifs(path);
  stringstream buffer;
  buffer << ifs.rdbuf();
  run(buffer.str());
  if (had_error)
    exit(65);
} */
void run_prompt(); /* {
  std::string line;
  while (true) {
    cout << "> ";
    getline(cin, line);
    if (line == "")
      break;
    run(line + '\n');
    had_error = false;
  }
} */
} // namespace helper
#endif // !HELPER

