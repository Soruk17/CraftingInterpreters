#ifndef SCANNER
#define SCANNER
#include "helper.hpp"
#include <unordered_map>

namespace Scanner {
struct nil {};
enum class TokenType {
  // token da un unico carattere
  LEFT_PAREN,
  RIGHT_PAREN,
  LEFT_BRACE,
  RIGHT_BRACE,
  COMMA,
  DOT,
  MINUS,
  PLUS,
  SEMICOLON,
  SLASH,
  STAR,

  // token da uno/due caratteri
  BANG,
  BANG_EQUAL,
  EQUAL,
  EQUAL_EQUAL,
  GREATER,
  GREATER_EQUAL,
  LESS,
  LESS_EQUAL,

  // literals
  IDENTIFIER,
  STRING,
  NUMBER,

  // keywords
  AND,
  CLASS,
  ELSE,
  FALSE,
  FUN,
  FOR,
  IF,
  NIL,
  OR,
  PRINT,
  RETURN,
  SUPER,
  THIS,
  TRUE,
  VAR,
  WHILE,

  EOOF,
};

struct Token {
  const TokenType type;
  const std::string lexeme;
  const std::variant<double, bool, std::string, nil> literal;
  const int line;
  Token(TokenType t, std::string s,
        std::variant<double, bool, std::string, nil> l, int li) : type{t}, lexeme{s},
    literal{l}, line{li} {}
  ~Token() {}
};
std::ostream &operator<<(std::ostream &os, const Token &t);
std::ostream &operator<<(std::ostream &os, TokenType type);
class Scanner {
public:
  const std::string source;
  Scanner(std::string s) : source{s} {
    keywords["and"] = TokenType::AND;
    keywords["class"] = TokenType::CLASS;
    keywords["else"] = TokenType::ELSE;
    keywords["false"] = TokenType::FALSE;
    keywords["for"] = TokenType::FOR;
    keywords["fun"] = TokenType::FUN;
    keywords["if"] = TokenType::IF;
    keywords["nil"] = TokenType::NIL;
    keywords["or"] = TokenType::OR;
    keywords["print"] = TokenType::PRINT;
    keywords["return"] = TokenType::RETURN;
    keywords["super"] = TokenType::SUPER;
    keywords["this"] = TokenType::THIS;
    keywords["true"] = TokenType::TRUE;
    keywords["var"] = TokenType::VAR;
    keywords["while"] = TokenType::WHILE;
  };
  std::vector<Token> scan_tokens();
  ~Scanner() {};

private:
  std::unordered_map<std::string, TokenType> keywords;
  std::vector<Token> tokens;
  int start = 0;
  int current = 0;
  int line = 1;
  bool source_end();
  void scan_token();
  char advance();
  void add_token(TokenType t);
  void add_token(TokenType t,
                 std::variant<double, bool, std::string, nil> literal);
  bool match(char c);
  char peek();
  void string();
  void number();
  char peekNext();
  void identifier();
  void multiline_comment();
};

} // namespace Scanner
#endif // !SCANNER
