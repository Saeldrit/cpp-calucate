#include "calculator.h"

#include <iostream>
#include <string>
#include <cmath>
#include <vector>

bool ReadNumber(Number &result) {
    if (!(std::cin >> result)) {
        std::cerr << "Error: Numeric operand expected" << std::endl;
        return false;
    }
    return true;
}

bool RunCalculatorCycle() {
    Number number = 0;
    bool ifWeCanUseCalculate = ReadNumber(number);

    if (!ifWeCanUseCalculate) {
        return false;
    }

    Number savedNumber = 0;
    bool wasSaved = false;

    std::string command;
    Number result = number;

    while (std::cin >> command) {
        if (command == "+") {
            if (!ReadNumber(number)) {
                break;
            }
            result += number;
        } else if (command == "=") {
            std::cout << result << std::endl;
        } else if (command == "*") {
            if (!ReadNumber(number)) {
                break;
            }
            result *= number;
        } else if (command == "**") {
            if (!ReadNumber(number)) {
                break;
            }
            result = std::pow(result, number);
        } else if (command == "/") {
            if (!ReadNumber(number)) {
                break;
            }
            result /= number;
        } else if (command == "-") {
            if (!ReadNumber(number)) {
                break;
            }
            result -= number;
        } else if (command == ":") {
            if (!ReadNumber(number)) {
                break;
            }
            result = number;
        } else if (command == "c") {
            result = 0;
        } else if (command == "q") {
            return true;
        } else if (command == "s") {
            wasSaved = true;
            savedNumber = result;
        } else if (command == "l") {
            if (!wasSaved) {
                std::cerr << "Error: Memory is empty" << std::endl;
            }
            result = savedNumber;
        } else {
            std::cerr << "Error: Unknown token " << command << std::endl;
            break;
        }
    }
    return true;
}
