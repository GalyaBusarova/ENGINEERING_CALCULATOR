#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include <string>
#include <vector>

// Parser реализует рекурсивный спуск.
// Каждый уровень рекурсии отвечает за свой приоритет операций:
// expression: + и -
// term:       * и /
// power:      ^
// unary:      унарные + и -
// primary:    числа, скобки, функции.
class Parser {
private:
    Lexer lexer;
    Token currentToken;
    std::vector<std::string> steps;

    void nextToken();
    void require(TokenType expectedType, const std::string& message);
    void addStep(const std::string& message);

    double parseExpression();
    double parseTerm();
    double parsePower();
    double parseUnary();
    double parsePrimary();
    double parseFunction(const std::string& functionName, double argument);

public:
    explicit Parser(const std::string& inputExpression);

    double calculate();
    std::vector<std::string> getSteps() const;
};

#endif
