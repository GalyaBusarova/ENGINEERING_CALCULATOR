#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <string>

// Lexer отвечает только за разбиение входной строки на токены.
// Например, строка "sin(1)+2.5e-3" превращается в последовательность:
// Identifier(sin), (, Number(1), ), +, Number(2.5e-3), End.
class Lexer {
private:
    std::string expression;
    std::size_t position;

    void skipSpaces();
    Token readNumber();
    Token readIdentifier();

public:
    explicit Lexer(const std::string& inputExpression);

    Token getToken();
    std::size_t getPosition() const;
};

#endif
