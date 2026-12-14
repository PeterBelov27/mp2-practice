#include "postfix_form.h"
#include <iostream>

ArithmeticExpression::ArithmeticExpression() : expression("") {}

ArithmeticExpression::ArithmeticExpression(const std::string& exp)
    : expression(exp) {
    validate();
}

bool ArithmeticExpression::isOperation(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')';
}

bool ArithmeticExpression::isOperand(char c) const {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

int ArithmeticExpression::getPriority(char c) const {
    if (c == '*' || c == '/') return 3;
    if (c == '+' || c == '-') return 2;
    if (c == '(') return 1;
    return 0;
}

void ArithmeticExpression::validate() const {
    if (expression.empty()) {
        throw std::string("Expression is empty");
    }

    int balance = 0;
    enum class State { Expect_Operand, Expect_Operation };
    State state = State::Expect_Operand;

    for (char c : expression) {
        if (c == ' ') continue;

        if (c == '(') balance++;
        else if (c == ')') balance--;
        if (balance < 0) {
            throw std::string("Wrong bracket order");
        }

        if (state == State::Expect_Operand) {
            if (isOperand(c)) {
                state = State::Expect_Operation;
            }
            else if (c != '(') {
                throw std::string("Expected operand");
            }
        }
        else {
            if (isOperation(c) && c != '(' && c != ')') {
                state = State::Expect_Operand;
            }
            else if (c != ')') {
                throw std::string("Expected operation");
            }
        }
    }

    if (balance != 0) {
        throw std::string("Wrong bracket order");
    }
    if (state != State::Expect_Operation) {
        throw std::string("Expression ends with operand");
    }
}

std::string ArithmeticExpression::GetPostfix() const {
    Stack<char> operands(10000);
    Stack<char> operations(10000);

    for (char c : expression) {
        if (c == ' ') continue;

        if (isOperand(c)) {
            operands.push(c);
        }
        else if (c == '(') {
            operations.push(c);
        }
        else if (c == ')') {
            while (operations.top() != '(') {
                operands.push(operations.top());
                operations.pop();
            }
            operations.pop();
        }
        else {
            while (!operations.is_empty() &&
                operations.top() != '(' &&
                getPriority(operations.top()) >= getPriority(c)) {
                operands.push(operations.top());
                operations.pop();
            }
            operations.push(c);
        }
    }

    while (!operations.is_empty()) {
        operands.push(operations.top());
        operations.pop();
    }

    std::string result = "";
    while (!operands.is_empty()) {
        result = operands.top() + result;
        operands.pop();
    }
    return result;
}

double ArithmeticExpression::Compute(const std::vector<std::pair<char, double>>& vars) const {
    std::string postfix = GetPostfix();
    Stack<double> values(10000);

    for (char c : postfix) {
        if (isOperand(c)) {
            double value = 0.0;
            bool found = false;
            for (const auto& p : vars) {
                if (p.first == c) {
                    value = p.second;
                    found = true;
                    break;
                }
            }
            if (!found) {
                throw std::string("Variable not found");
            }
            values.push(value);
        }
        else {
            double op2 = values.top();
            values.pop();
            double op1 = values.top();
            values.pop();

            double result = 0.0;
            switch (c) {
            case '+': result = op1 + op2; break;
            case '-': result = op1 - op2; break;
            case '*': result = op1 * op2; break;
            case '/':
                if (op2 == 0.0) {
                    throw std::string("Division by zero");
                }
                result = op1 / op2;
                break;
            }
            values.push(result);
        }
    }
    return values.top();
}

std::vector<char> ArithmeticExpression::GetUnique() const {
    std::vector<char> unique;
    for (char c : expression) {
        if (isOperand(c)) {
            bool is_unique = true;
            for (char var : unique) {
                if (c == var) {
                    is_unique = false;
                    break;
                }
            }
            if (is_unique) {
                unique.push_back(c);
            }
        }
    }
    return unique;
}

std::vector<std::pair<char, double>> ArithmeticExpression::MakeVectorPair() const {
    std::vector<char> unique_vars = GetUnique();
    std::vector<std::pair<char, double>> vars;

    std::cout << "Enter variable values:" << std::endl;
    for (char c : unique_vars) {
        double value;
        std::cout << c << " = ";
        std::cin >> value;
        vars.push_back(std::make_pair(c, value));
    }
    return vars;
}