#include <string>
#include <format>

#ifndef TOKEN_H
#define TOKEN_H

enum class TokenType { Operator, Number, Parens, End };

struct Token {
  TokenType type;
  std::string value;

  std::string to_string() {
    return std::format("[TokenType: {}, Value: {}]", static_cast<int>(type), value);
  }
};

#endif