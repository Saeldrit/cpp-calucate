#include <calculator.h>
#include <cmath>

double Calculator::addition(double n) {
    SetLeftOperand(GetLeftOperand() + n);
    return GetLeftOperand();
}

double Calculator::substraction(double n) {
    SetLeftOperand(GetLeftOperand() - n);
    return GetLeftOperand();
}

double Calculator::division(double n) {
    SetLeftOperand(GetLeftOperand() / n);
    return GetLeftOperand();
}

double Calculator::multiplication(double n) {
    SetLeftOperand(GetLeftOperand() * n);
    return GetLeftOperand();
}

double Calculator::power(double n) {
    SetLeftOperand(std::pow(GetLeftOperand(), n));
    return GetLeftOperand();
}
