#include "scanner.hpp"
#include "helper.hpp"
#include <cctype>
#include <stdexcept>
#include <string>
#include <vector>
std::ostream &Scanner::operator<<(std::ostream &os, TokenType type) {
  switch (type) {
    // Token da un unico carattere
  case TokenType::LEFT_PAREN:
    return os << "LEFT_PAREN";
  case TokenType::RIGHT_PAREN:
    return os << "RIGHT_PAREN";
  case TokenType::LEFT_BRACE:
    return os << "LEFT_BRACE";
  case TokenType::RIGHT_BRACE:
    return os << "RIGHT_BRACE";
  case TokenType::COMMA:
    return os << "COMMA";
  case TokenType::DOT:
    return os << "DOT";
  case TokenType::MINUS:
    return os << "MINUS";
  case TokenType::PLUS:
    return os << "PLUS";
  case TokenType::SEMICOLON:
    return os << "SEMICOLON";
  case TokenType::SLASH:
    return os << "SLASH";
  case TokenType::STAR:
    return os << "STAR";

  // Token da uno/due caratteri
  case TokenType::BANG:
    return os << "BANG";
  case TokenType::BANG_EQUAL:
    return os << "BANG_EQUAL";
  case TokenType::EQUAL:
    return os << "EQUAL";
  case TokenType::EQUAL_EQUAL:
    return os << "EQUAL_EQUAL";
  case TokenType::GREATER:
    return os << "GREATER";
  case TokenType::GREATER_EQUAL:
    return os << "GREATER_EQUAL";
  case TokenType::LESS:
    return os << "LESS";
  case TokenType::LESS_EQUAL:
    return os << "LESS_EQUAL";

  // Literals
  case TokenType::IDENTIFIER:
    return os << "IDENTIFIER";
  case TokenType::STRING:
    return os << "STRING";
  case TokenType::NUMBER:
    return os << "NUMBER";

  // Keywords
  case TokenType::AND:
    return os << "AND";
  case TokenType::CLASS:
    return os << "CLASS";
  case TokenType::ELSE:
    return os << "ELSE";
  case TokenType::FALSE:
    return os << "FALSE";
  case TokenType::FUN:
    return os << "FUN";
  case TokenType::FOR:
    return os << "FOR";
  case TokenType::IF:
    return os << "IF";
  case TokenType::NIL:
    return os << "NIL";
  case TokenType::OR:
    return os << "OR";
  case TokenType::PRINT:
    return os << "PRINT";
  case TokenType::RETURN:
    return os << "RETURN";
  case TokenType::SUPER:
    return os << "SUPER";
  case TokenType::THIS:
    return os << "THIS";
  case TokenType::TRUE:
    return os << "TRUE";
  case TokenType::VAR:
    return os << "VAR";
  case TokenType::WHILE:
    return os << "WHILE";
  case TokenType::EOOF:
    return os << "EOF";
  default:
    return os << "UNKNOWN_TOKEN";
  }
}

std::ostream &Scanner::operator<<(std::ostream &os, const Token &t) {
  os << t.type << ' ' << t.lexeme << ' ';
  if (std::holds_alternative<double>(t.literal)) {
    os << std::get<double>(t.literal);
  } else if (std::holds_alternative<bool>(t.literal)) {
    os << std::get<bool>(t.literal);
  } else if (std::holds_alternative<std::string>(t.literal)) {
    os << std::get<std::string>(t.literal);
  } else {
    os << "nil";
  }
  return os;
}
std::vector<Scanner::Token> Scanner::Scanner::scan_tokens() {
  while (!source_end()) {
    start = current;
    scan_token();
  }
  tokens.push_back(Token(TokenType::EOOF, "", nil(), line));
  return tokens;
}

bool Scanner::Scanner::source_end() { return current >= source.length(); }
void Scanner::Scanner::scan_token() {
  char c = advance();
  switch (c) {
  case '(':
    add_token(TokenType::LEFT_PAREN);
    break;
  case ')':
    add_token(TokenType::RIGHT_PAREN);
    break;
  case '{':
    add_token(TokenType::LEFT_BRACE);
    break;
  case '}':
    add_token(TokenType::RIGHT_BRACE);
    break;
  case ',':
    add_token(TokenType::COMMA);
    break;
  case '.':
    add_token(TokenType::DOT);
    break;
  case '-':
    add_token(TokenType::MINUS);
    break;
  case '+':
    add_token(TokenType::PLUS);
    break;
  case ';':
    add_token(TokenType::SEMICOLON);
    break;
  case '*':
    add_token(TokenType::STAR);
    break;
  case '/':
    if (match('*')) {
      multiline_comment();
    } else if (match('/')) {
      while (peek() != '\n' && !source_end())
        advance();
    } else {
      add_token(TokenType::SLASH);
    }
    break;
  case '!':
    add_token(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
    break;
  case '=':
    add_token(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
    break;
  case '<':
    add_token(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
    break;
  case '>':
    add_token(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
    break;
  case ' ':
  case '\r':
  case '\t':
    break;
  case '\n':
    ++line;
    break;
  case '"':
    string();
    break;
  default:
    if (std::isdigit(c)) {
      number();
    } else if (std::isalpha(c)) {
      identifier();
    } else {
      helper::error(line, "Unexpected character");
    }
    break;
  }
}
void Scanner::Scanner::number() {
  while (std::isdigit(peek()))
    advance();
  if (peek() == '.' && std::isdigit(peekNext())) {
    advance(); // consume '.'
    while (std::isdigit(peek())) {
      advance();
    }
  }

  add_token(TokenType::NUMBER,
            std::stod(std::string(&source[start], &source[current])));
}
char Scanner::Scanner::advance() { return source.at(current++); }
bool Scanner::Scanner::match(char c) {
  if (source_end())
    return false;
  if (source.at(current) != c)
    return false;
  current++;
  return true;
}
char Scanner::Scanner::peek() {
  if (source_end())
    return '\0';
  return source.at(current);
}
void Scanner::Scanner::string() {
  while (peek() != '"' && !source_end()) {
    if (peek() == '\n')
      ++line;
    advance();
  }

  if (source_end()) {
    helper::error(line, "unterminated string");
    return;
  }

  advance(); // last '"'
  std::string value(&source[start + 1], &source[current - 1]);
  add_token(TokenType::STRING, value);
}

void Scanner::Scanner::add_token(TokenType t) { add_token(t, nil()); }

void Scanner::Scanner::add_token(
    TokenType t, std::variant<double, bool, std::string, nil> literal) {
  std::string text(std::string(&source[start], &source[current]));
  tokens.push_back(Token(t, text, literal, line));
}

char Scanner::Scanner::peekNext() {
  if (current + 1 >= source.size())
    return '\0';
  return source.at(current + 1);
}

void Scanner::Scanner::identifier() {
  while (std::isalnum(peek()))
    advance();
  std::string text(&source[start], &source[current]);
  TokenType t;
  try {
    t = {keywords.at(text)};
  } catch (std::out_of_range) {
    t = {TokenType::IDENTIFIER};
  }
  add_token(t);
}

void Scanner::Scanner::multiline_comment() {
  while (!source_end() && !(peek() == '*' && peekNext() == '/')) {
    char c = advance();
    if (c == '/' && match('*')) multiline_comment();
    if (c == '\n') ++line;
  }
  if (source_end()) {
    helper::error(line, "Multi Line comment not closed\n");
    return;
  }
  advance(); advance();
}
