#include "parser.h"
#include <iostream>
#include <format>

Token Parser::peek() {
  if (index >= tokenStream.size()) {
    return Token{TokenType::End, ""};
  }
  return tokenStream.at(index);
}

Token Parser::consume() {
  Token curr = peek();
  if (index < tokenStream.size()) {
    ++index;
  }
  return curr;
}

Token Parser::expectValue(std::string value) {
  Token curr = peek();
  if (index < tokenStream.size() && curr.value == value) {
    ++index;
    return curr;
  }
  std::cerr << std::format("ParserError: expected {} value instead of {}", value, curr.value) << std::endl;
  std::exit(1);
}

std::string Parser::isMultOp(const std::string op) {
  return (op == "*" || op == "/" || op == "%") ? op : "";
}
std::string Parser::isAddOp(const std::string op) {
  return (op == "+" || op == "-") ? op : "";
}

std::unique_ptr<Node> Parser::parse(std::string input) {
  tokenStream = Tokenizer::tokenize(input);
  index = 0;
  Node expression;

  if (tokenStream.size() <= 1 && tokenStream.at(0).type == TokenType::End) {
    return nullptr;
  }

  auto ast = parseAddExpression();

  if (peek().type != TokenType::End) {
    std::cerr << "ParserError: Unexpected trailing tokens: " << peek().value << "\n";
    exit(1);
  }

  return ast;
}

std::unique_ptr<Node> Parser::parseAddExpression() {
  auto left{parseMultExpression()};
  std::string op;

  while (peek().type == TokenType::Operator &&
         !(op = isAddOp(peek().value)).empty()) {
    consume();
    auto right{parseMultExpression()};
    auto expression{std::make_unique<BinaryExpression>()};
    expression->type = NodeType::BinaryExpression;
    expression->left = std::move(left);
    expression->right = std::move(right);
    expression->op = op;
    left = std::move(expression);
  }
  return left;
}

std::unique_ptr<Node> Parser::parseMultExpression() {
  auto left{parseLiteral()};
  std::string op;

  while (peek().type == TokenType::Operator &&
         !(op = isMultOp(peek().value)).empty()) {
    consume();
    auto right{parseLiteral()};
    auto expression{std::make_unique<BinaryExpression>()};
    expression->type = NodeType::BinaryExpression;
    expression->left = std::move(left);
    expression->right = std::move(right);
    expression->op = op;
    left = std::move(expression);
  }
  return left;
}

std::unique_ptr<Node> Parser::parseLiteral() {
  Token currToken{peek()};

  switch (currToken.type) {
    case TokenType::Number: {
      consume();
      auto number{std::make_unique<NumberLiteral>()};
      number->type = NodeType::NumberLiteral;
      number->value = currToken.value;
      return number;
    }
    case TokenType::Parens: {
      if (currToken.value != "(") {
        std::cerr << "ParserError: expected '(' but found '" << currToken.value << "'\n";
        std::exit(1);
      }
      consume();
      std::unique_ptr<Node> expr{ parseAddExpression() };
      expectValue(")");
      return expr;
    }
    case TokenType::End:
      return nullptr;
    default:
      std::cerr << "ParserError: unexpected token: " << currToken.to_string();
      std::exit(1);
  }
}