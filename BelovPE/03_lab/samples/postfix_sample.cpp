#include "postfix_form.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Arithmetic expression calculator" << std::endl;
    std::cout << "Enter your expression: ";

    std::string line;
    std::getline(std::cin, line);

    try {
        ArithmeticExpression exp(line);

        std::string postfix = exp.GetPostfix();
        std::cout << "Infix form: " << line << std::endl;
        std::cout << "Postfix form: " << postfix << std::endl;

        std::vector<std::pair<char, double>> vars = exp.MakeVectorPair();
        double result = exp.Compute(vars);

        std::cout << "Result: " << result << std::endl;
    }
    catch (const std::string& e) {
        std::cout << "Error: " << e << std::endl;
    }

    return 0;
}