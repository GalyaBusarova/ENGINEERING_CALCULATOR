#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>
#include <vector>

class CalculationResult 
{
private:
    double value;
    std::vector<std::string> steps;

public:
    CalculationResult(double resultValue, const std::vector<std::string>& resultSteps);

    double getValue() const;
    std::vector<std::string> getSteps() const;
};

// Calculator — внешний интерфейс проекта.
// В main.cpp мы не работаем напрямую с Parser и Lexer, а вызываем этот класс.
class Calculator {
public:
    CalculationResult calculate(const std::string& expression) const;
};

#endif
