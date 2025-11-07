#pragma once

class Calculator {

public:
    void SetLeftOperand(double n) {
        left_operand_ = n;
    }

    double GetLeftOperand() {
        return left_operand_;
    }

    double addition(double n);
    double substraction(double n);
    double division(double n);
    double multiplication(double n);
    double power(double n);

private:

    double left_operand_ = 0;
};
