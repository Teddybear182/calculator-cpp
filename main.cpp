#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>

#include "parser/nodes.h"
#include "parser/parser.h"
#include "evaluator/evaluator.h"

int main() {
  Parser parser;
  Evaluator evaluator;
  std::string input;
  std::cout << std::fixed << std::setprecision(2);

  do {
    input = "";
    std::getline(std::cin, input);
    std::unique_ptr<Node> expr = parser.parse(input);
    //std::cout << expr->to_string();

    double value{ evaluator.evaluate(std::move(expr)) };
    std::cout << value;
    std::cout << "\n";

  } while (input != "q");

  return 0;
}