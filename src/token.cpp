#include "token.h"

Token::Token() : type(TokenType::Unknown), value(0.0), text("") {}

Token::Token(TokenType tokenType, double tokenValue, const std::string& tokenText)
    : type(tokenType), value(tokenValue), text(tokenText) {}

TokenType Token::getType() const {
    return type;
}

double Token::getValue() const {
    return value;
}

std::string Token::getText() const {
    return text;
}

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::Number:
            return "Number";
        case TokenType::Plus:
            return "Plus";
        case TokenType::Minus:
            return "Minus";
        case TokenType::Multiply:
            return "Multiply";
        case TokenType::Divide:
            return "Divide";
        case TokenType::Power:
            return "Power";
        case TokenType::LeftBracket:
            return "LeftBracket";
        case TokenType::RightBracket:
            return "RightBracket";
        case TokenType::Identifier:
            return "Identifier";
        case TokenType::End:
            return "End";
        default:
            return "Unknown";
    }
}
