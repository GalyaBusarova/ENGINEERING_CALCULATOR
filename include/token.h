#ifndef TOKEN_H
#define TOKEN_H

#include <string>

// Тип токена показывает, что именно мы сейчас прочитали из строки:
// число, операцию, скобку, имя функции или конец выражения.
enum class TokenType {
    Number,
    Plus,
    Minus,
    Multiply,
    Divide,
    Power,
    LeftBracket,
    RightBracket,
    Identifier,
    End,
    Unknown
};

class Token {
private:
    TokenType type;
    double value;
    std::string text;

public:
    Token();
    Token(TokenType tokenType, double tokenValue, const std::string& tokenText);

    TokenType getType() const;
    double getValue() const;
    std::string getText() const;
};

std::string tokenTypeToString(TokenType type);

#endif
