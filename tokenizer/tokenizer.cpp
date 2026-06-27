#include "tokenizer.h"
#include <iostream>

std::vector<Token> Tokenizer::tokenize(const std::string input) {
  std::vector<Token> tokens;
  size_t index{0};

  while (index < input.length()) {
    char ch{input.at(index)};

    if (std::isspace(ch)) {
      ++index;
      continue;
    }

    if (std::isdigit(ch)) {
      tokens.push_back(read_num(input, index));
    } else if (is_operator(ch)) {
      tokens.push_back(read_op(input, index));
    } else if (ch == '(' || ch == ')') {
      Token tkn{ TokenType::Parens, std::string(1, ch) };
      tokens.push_back(tkn);
      ++index;
    } else {
      std::cerr << "Unexpected char: '" << ch << "'\n";
      std::exit(1);
    }
  }
  tokens.push_back({ TokenType::End, "" });
  return tokens;
};

Token Tokenizer::read_num(const std::string& source, size_t& index) {
  std::string value{ read_int(source, index) };

  if (index < source.length() && source.at(index) == '.') {
    ++index;
    value += '.' + read_int(source, index);
  }
  return {TokenType::Number, value};
};

std::string Tokenizer::read_int(const std::string& source, size_t& index) {
  std::string value;
  while (index < source.length() && std::isdigit(source.at(index))) {
    value += source.at(index);
    ++index;
  }
  return value;
}

Token Tokenizer::read_op(const std::string& source, size_t& index) {
  std::string value{source.at(index)};
  ++index;
  return {TokenType::Operator, value};
};

bool Tokenizer::is_operator(char ch) {
  switch (ch) {
    case '+':
    case '-':
    case '*':
    case '/':
    case '%':
      return true;

    default:
      return false;
  }
};
