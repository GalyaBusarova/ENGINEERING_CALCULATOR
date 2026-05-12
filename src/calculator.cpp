#include "calculator.h"
#include "parser.h"

CalculationResult::CalculationResult(double resultValue, const std::vector<std::string>& resultSteps)
    : value(resultValue), steps(resultSteps) {}

double CalculationResult::getValue() const {
    return value;
}

std::vector<std::string> CalculationResult::getSteps() const {
    return steps;
}

CalculationResult Calculator::calculate(const std::string& expression) const {
    Parser parser(expression);
    double value = parser.calculate();
    return CalculationResult(value, parser.getSteps());
}
