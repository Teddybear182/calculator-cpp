#include <memory>
#include <vector>

#include "nodes.h"
#include "../tokenizer/token.h"
#include "../tokenizer/tokenizer.h"

class Parser {
  std::vector<Token> tokenStream{};
  size_t index{0};

  Token peek();
  Token consume();
  Token expectValue(std::string value);
  std::string isMultOp(const std::string op);
  std::string isAddOp(const std::string op);

 public:
  std::unique_ptr<Node> parse(std::string input);

 private:
  std::unique_ptr<Node> parseMultExpression();
  std::unique_ptr<Node> parseAddExpression();
  std::unique_ptr<Node> parseLiteral();
};