#include "calculator.h"
#include "calculator_exception.h"
#include <cmath>
#include <iostream>
#include <string>

bool isEqual(double a, double b) {
    return std::fabs(a - b) < 1e-9;
}

void checkExpression(const Calculator& calculator, const std::string& expression, double expected) {
    double actual = calculator.calculate(expression).getValue();

    if (!isEqual(actual, expected)) {
        std::cerr << "Ошибка теста: " << expression << "\n";
        std::cerr << "Ожидалось: " << expected << "\n";
        std::cerr << "Получено: " << actual << "\n";
        std::exit(1);
    }
}

void checkError(const Calculator& calculator, const std::string& expression) {
    try {
        calculator.calculate(expression);
    } catch (const CalculatorException&) {
        return;
    }

    std::cerr << "Ошибка теста: выражение должно было завершиться ошибкой: " << expression << "\n";
    std::exit(1);
}

int main() {
    Calculator calculator;

    checkExpression(calculator, "2+3*4", 14.0);
    checkExpression(calculator, "(2+3)*4", 20.0);
    checkExpression(calculator, "2^3^2", 512.0);
    checkExpression(calculator, "sin(0)+cos(0)", 1.0);
    checkExpression(calculator, "sqrt(16)+abs(-3)", 7.0);
    checkExpression(calculator, "1.2e-10 * 10", 1.2e-9);
    checkExpression(calculator, "log(exp(2))", 2.0);

    checkError(calculator, "1 / 0");
    checkError(calculator, "log(-1)");
    checkError(calculator, "sin(1");

    std::cout << "Все тесты успешно пройдены.\n";
    return 0;
}
