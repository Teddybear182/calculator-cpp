#include <format>
#include <memory>
#include <string>

#ifndef NODE_H
#define NODE_H

enum class NodeType { NumberLiteral, BinaryExpression };

struct Node {
  NodeType type;

  virtual ~Node() = default;

  virtual std::string to_string() const {
    return std::format("NodeType: {}", static_cast<int>(type));
  }
};

struct BinaryExpression : Node {
  std::unique_ptr<Node> left;
  std::unique_ptr<Node> right;
  std::string op;

  std::string to_string() const override {
    return std::format("NodeType: {}, lvalue: [{}], rvalue: [{}], op: {}",
                       static_cast<int>(type),
                       left ? left->to_string() : "null",
                       right ? right->to_string() : "null", op);
  }
};

struct NumberLiteral : Node {
  std::string value;

  std::string to_string() const override {
    return std::format("NodeType: {}, NodeValue: {}", static_cast<int>(type),
                       value);
  }
};

#endif