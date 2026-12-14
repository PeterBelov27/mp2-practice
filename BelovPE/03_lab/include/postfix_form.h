#ifndef __POSTFIX_FORM_H__
#define __POSTFIX_FORM_H__

#include <string>
#include <vector>
#include <map>
#include "stack.h"

class ArithmeticExpression {
private:
    std::string expression;

    bool isOperation(char c) const;
    bool isOperand(char c) const;
    int getPriority(char c) const;
    void validate() const;
    std::vector<char> GetUnique() const;

public:
    ArithmeticExpression();
    ArithmeticExpression(const std::string& exp);
    std::string GetPostfix() const;
    double Compute(const std::vector<std::pair<char, double>>& vars) const;
    std::vector<std::pair<char, double>> MakeVectorPair() const;
};

#endif