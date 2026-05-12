#include "calculator.h"
#include "calculator_exception.h"
#include <iomanip>
#include <iostream>
#include <string>

void printHelp() {
    std::cout << "\nИнженерный калькулятор\n";
    std::cout << "Поддерживаются операции: +, -, *, /, ^\n";
    std::cout << "Поддерживаются функции: sin, cos, tan, log, ln, lg, exp, sqrt, abs\n";
    std::cout << "Числа можно вводить в обычной и экспоненциальной форме: 1.2e-10\n";
    std::cout << "Примеры:\n";
    std::cout << "  2 + 3 * 4\n";
    std::cout << "  sin(0) + cos(0)\n";
    std::cout << "  exp(1) + log(10)\n";
    std::cout << "  sqrt(16) + 2^3\n";
    std::cout << "\nДля выхода введите exit.\n\n";
}

int main() {
    Calculator calculator;
    std::string expression;

    printHelp();

    while (true) {
        std::cout << "Введите выражение: ";
        std::getline(std::cin, expression);

        if (expression == "exit" || expression == "quit") {
            std::cout << "Работа программы завершена.\n";
            break;
        }

        if (expression.empty()) {
            continue;
        }

        try {
            CalculationResult result = calculator.calculate(expression);

            std::cout << "\nШаги вычисления:\n";
            std::vector<std::string> steps = result.getSteps();
            for (std::size_t i = 0; i < steps.size(); i++) {
                std::cout << std::setw(3) << i + 1 << ". " << steps[i] << "\n";
            }

            std::cout << std::setprecision(15);
            std::cout << "\nОтвет: " << result.getValue() << "\n\n";
        } catch (const CalculatorException& error) {
            std::cout << "Ошибка: " << error.what() << "\n\n";
        }
    }

    return 0;
}
