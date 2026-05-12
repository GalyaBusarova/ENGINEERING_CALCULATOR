#include "lexer.h"
#include "calculator_exception.h"
#include <cctype>
#include <cstdlib>

Lexer::Lexer(const std::string& inputExpression)
    : expression(inputExpression), position(0) {}

std::size_t Lexer::getPosition() const {
    return position;
}

void Lexer::skipSpaces() {
    while (position < expression.size() && std::isspace(static_cast<unsigned char>(expression[position]))) {
        position++;
    }
}

Token Lexer::readNumber() {
    std::size_t start = position;
    bool hasDigit = false;

    while (position < expression.size() && std::isdigit(static_cast<unsigned char>(expression[position]))) {
        hasDigit = true;
        position++;
    }

    if (position < expression.size() && expression[position] == '.') {
        position++;
        while (position < expression.size() && std::isdigit(static_cast<unsigned char>(expression[position]))) {
            hasDigit = true;
            position++;
        }
    }

    // Поддержка экспоненциальной формы: 1.2e-10, 3E5.
    if (position < expression.size() && (expression[position] == 'e' || expression[position] == 'E')) {
        std::size_t exponentPosition = position;
        position++;

        if (position < expression.size() && (expression[position] == '+' || expression[position] == '-')) {
            position++;
        }

        bool hasExponentDigit = false;
        while (position < expression.size() && std::isdigit(static_cast<unsigned char>(expression[position]))) {
            hasExponentDigit = true;
            position++;
        }

        if (!hasExponentDigit) {
            throw CalculatorException("Некорректная экспоненциальная запись около позиции " + std::to_string(exponentPosition));
        }
    }

    if (!hasDigit) {
        throw CalculatorException("Некорректное число около позиции " + std::to_string(start));
    }

    std::string numberText = expression.substr(start, position - start);
    return Token(TokenType::Number, std::strtod(numberText.c_str(), nullptr), numberText);
}

Token Lexer::readIdentifier() {
    std::size_t start = position;

    while (position < expression.size() && std::isalpha(static_cast<unsigned char>(expression[position]))) {
        position++;
    }

    std::string identifier = expression.substr(start, position - start);
    return Token(TokenType::Identifier, 0.0, identifier);
}

Token Lexer::getToken() {
    skipSpaces();

    if (position >= expression.size()) {
        return Token(TokenType::End, 0.0, "");
    }

    char current = expression[position];

    if (std::isdigit(static_cast<unsigned char>(current)) || current == '.') {
        return readNumber();
    }

    if (std::isalpha(static_cast<unsigned char>(current))) {
        return readIdentifier();
    }

    position++;

    switch (current) {
        case '+':
            return Token(TokenType::Plus, 0.0, "+");
        case '-':
            return Token(TokenType::Minus, 0.0, "-");
        case '*':
            return Token(TokenType::Multiply, 0.0, "*");
        case '/':
            return Token(TokenType::Divide, 0.0, "/");
        case '^':
            return Token(TokenType::Power, 0.0, "^");
        case '(':
            return Token(TokenType::LeftBracket, 0.0, "(");
        case ')':
            return Token(TokenType::RightBracket, 0.0, ")");
        default:
            throw CalculatorException("Неизвестный символ '" + std::string(1, current) + "' около позиции " + std::to_string(position - 1));
    }
}
