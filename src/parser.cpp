#include "parser.h"
#include "calculator_exception.h"
#include <cmath>
#include <iomanip>
#include <sstream>

Parser::Parser(const std::string& inputExpression)
    : lexer(inputExpression), currentToken() {
    nextToken();
}

void Parser::nextToken() {
    currentToken = lexer.getToken();
}

void Parser::require(TokenType expectedType, const std::string& message) {
    if (currentToken.getType() != expectedType) {
        throw CalculatorException(message + ". Получен токен: " + tokenTypeToString(currentToken.getType()));
    }
}

void Parser::addStep(const std::string& message) {
    steps.push_back(message);
}

std::vector<std::string> Parser::getSteps() const {
    return steps;
}

double Parser::calculate() {
    double result = parseExpression();

    if (currentToken.getType() != TokenType::End) {
        throw CalculatorException("После конца выражения остался лишний токен: " + currentToken.getText());
    }

    return result;
}

// expression = term { ('+' | '-') term }
// Здесь обрабатываются операции с самым низким приоритетом.
double Parser::parseExpression() {
    double result = parseTerm();

    while (currentToken.getType() == TokenType::Plus || currentToken.getType() == TokenType::Minus) {
        Token operation = currentToken;
        nextToken();
        double right = parseTerm();

        if (operation.getType() == TokenType::Plus) {
            addStep("Выполняем сложение: " + std::to_string(result) + " + " + std::to_string(right));
            result += right;
        } else {
            addStep("Выполняем вычитание: " + std::to_string(result) + " - " + std::to_string(right));
            result -= right;
        }
    }

    return result;
}

// term = power { ('*' | '/') power }
// Умножение и деление имеют больший приоритет, чем сложение и вычитание.
double Parser::parseTerm() {
    double result = parsePower();

    while (currentToken.getType() == TokenType::Multiply || currentToken.getType() == TokenType::Divide) {
        Token operation = currentToken;
        nextToken();
        double right = parsePower();

        if (operation.getType() == TokenType::Multiply) {
            addStep("Выполняем умножение: " + std::to_string(result) + " * " + std::to_string(right));
            result *= right;
        } else {
            if (std::fabs(right) < 1e-15) {
                throw CalculatorException("Деление на ноль");
            }
            addStep("Выполняем деление: " + std::to_string(result) + " / " + std::to_string(right));
            result /= right;
        }
    }

    return result;
}

// power = unary [ '^' power ]
// Степень сделана правоассоциативной: 2^3^2 = 2^(3^2).
double Parser::parsePower() {
    double left = parseUnary();

    if (currentToken.getType() == TokenType::Power) {
        nextToken();
        double right = parsePower();
        addStep("Возводим в степень: " + std::to_string(left) + " ^ " + std::to_string(right));
        left = std::pow(left, right);

        if (!std::isfinite(left)) {
            throw CalculatorException("Получилось некорректное значение при возведении в степень");
        }
    }

    return left;
}

// unary = ('+' | '-') unary | primary
// Этот уровень нужен, чтобы корректно считать выражения вида -5, +sin(1), --2.
double Parser::parseUnary() {
    if (currentToken.getType() == TokenType::Plus) {
        nextToken();
        return parseUnary();
    }

    if (currentToken.getType() == TokenType::Minus) {
        nextToken();
        double value = parseUnary();
        addStep("Применяем унарный минус к числу " + std::to_string(value));
        return -value;
    }

    return parsePrimary();
}

// primary = number | '(' expression ')' | function '(' expression ')'
// На этом уровне находятся самые маленькие части выражения.
double Parser::parsePrimary() {
    if (currentToken.getType() == TokenType::Number) {
        double value = currentToken.getValue();
        addStep("Читаем число: " + currentToken.getText());
        nextToken();
        return value;
    }

    if (currentToken.getType() == TokenType::LeftBracket) {
        nextToken();
        double value = parseExpression();
        require(TokenType::RightBracket, "Ожидалась закрывающая скобка");
        nextToken();
        return value;
    }

    if (currentToken.getType() == TokenType::Identifier) {
        std::string functionName = currentToken.getText();
        nextToken();

        require(TokenType::LeftBracket, "После имени функции ожидалась открывающая скобка");
        nextToken();

        double argument = parseExpression();

        require(TokenType::RightBracket, "После аргумента функции ожидалась закрывающая скобка");
        nextToken();

        return parseFunction(functionName, argument);
    }

    throw CalculatorException("Ожидалось число, скобка или функция, но получен токен: " + tokenTypeToString(currentToken.getType()));
}

double Parser::parseFunction(const std::string& functionName, double argument) {
    double result = 0.0;

    if (functionName == "sin") {
        result = std::sin(argument);
    } else if (functionName == "cos") {
        result = std::cos(argument);
    } else if (functionName == "tan") {
        result = std::tan(argument);
    } else if (functionName == "log" || functionName == "ln") {
        if (argument <= 0.0) {
            throw CalculatorException("Логарифм определён только для положительных чисел");
        }
        result = std::log(argument);
    } else if (functionName == "lg") {
        if (argument <= 0.0) {
            throw CalculatorException("Десятичный логарифм определён только для положительных чисел");
        }
        result = std::log10(argument);
    } else if (functionName == "exp") {
        result = std::exp(argument);
    } else if (functionName == "sqrt") {
        if (argument < 0.0) {
            throw CalculatorException("Корень определён только для неотрицательных чисел");
        }
        result = std::sqrt(argument);
    } else if (functionName == "abs") {
        result = std::fabs(argument);
    } else {
        throw CalculatorException("Неизвестная функция: " + functionName);
    }

    if (!std::isfinite(result)) {
        throw CalculatorException("Функция " + functionName + " вернула некорректное значение");
    }

    addStep("Вычисляем функцию " + functionName + "(" + std::to_string(argument) + ") = " + std::to_string(result));
    return result;
}
