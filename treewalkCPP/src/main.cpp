#include <_stdio.h>
#include <iostream>
#include "helper.hpp"

int main(int argc, char *argv[]) {
  if (argc > 2) {
    std::cout << "Usage: scpplox [file]\n";
    return 64;
  } else if (argc == 2) {
    helper::run_file(argv[1]);
  } else {
    helper::run_prompt();
  }
}
