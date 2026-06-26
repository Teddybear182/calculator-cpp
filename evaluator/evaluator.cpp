#include "evaluator.h"
#include <iostream>

double Evaluator::evaluate(std::unique_ptr<Node> expr) {
	NodeType exprType{ expr->type };

	switch (exprType) {
	case NodeType::NumberLiteral:
		return evaluateNumberLiteral(std::move(expr));
	case NodeType::BinaryExpression:
		return evaluateBinaryExpr(std::move(expr));
	default:
		std::cerr << "EvaluatorError: unidentified expression: " << expr->to_string();
		return 0.0;
	}
}

double Evaluator::evaluateNumberLiteral(std::unique_ptr<Node> expr) {
	NumberLiteral& numberLiteral{ static_cast<NumberLiteral&>(*expr)};
	return std::stod(numberLiteral.value);
}

double Evaluator::evaluateBinaryExpr(std::unique_ptr<Node> expr) {
	BinaryExpression& binaryExpr{ static_cast<BinaryExpression&>(*expr) };
	double left = evaluate(std::move(binaryExpr.left));
	double right = evaluate(std::move(binaryExpr.right));

	if (binaryExpr.op == "+") {
		return left + right;
	}
	else if (binaryExpr.op == "-") {
		return left - right;
	}
	else if (binaryExpr.op == "*") {
		return left * right;
	}
	else if (binaryExpr.op == "/") {
		if (right == 0.0) {
			std::cerr << "EvaluatorError: Division by zero.\n";
			return 0.0;
		}
		return left / right;
	}
	else if (binaryExpr.op == "%") {
		if (right == 0.0) {
			std::cerr << "EvaluatorError: Modulo by zero.\n";
			return 0.0;
		}
		return std::fmod(left, right);
	}
	std::cerr << "EvaluatorError: unknown binary operator: " << binaryExpr.op << "\n";
	return 0.0;
}