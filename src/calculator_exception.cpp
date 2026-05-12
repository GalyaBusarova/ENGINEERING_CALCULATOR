#include "calculator_exception.h"

CalculatorException::CalculatorException(const std::string& message)
    : std::runtime_error(message) {}
