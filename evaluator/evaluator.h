#include "../parser/nodes.h"


class Evaluator {
public:
	double evaluate(std::unique_ptr<Node> expr);
	double evaluateNumberLiteral(std::unique_ptr<Node> expr);
	double evaluateBinaryExpr(std::unique_ptr<Node> expr);
};