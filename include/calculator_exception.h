#ifndef CALCULATOR_EXCEPTION_H
#define CALCULATOR_EXCEPTION_H

#include <stdexcept>
#include <string>

// Отдельный класс ошибки нужен, чтобы отличать ошибки калькулятора
// от остальных ошибок программы.
class CalculatorException : public std::runtime_error 
{
public:
    explicit CalculatorException(const std::string& message);
};

#endif
