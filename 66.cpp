#include <iostream>
#include <string>
#include <stdexcept>
#include <cctype>

// Function to evaluate a mathematical expression
double evaluateExpression(const std::string& expression) {
    // Simple recursive descent parser for basic arithmetic expressions
    size_t pos = 0;
    return parseExpression(expression, pos);
}

// Recursive descent parser functions
double parseExpression(const std::string& expression, size_t& pos) {
    double value = parseTerm(expression, pos);
    while (pos < expression.length() && (expression[pos] == '+' || expression[pos] == '-')) {
        char op = expression[pos++];
        double term = parseTerm(expression, pos);
        if (op == '+') {
            value += term;
        } else {
            value -= term;
        }
    }
    return value;
}

double parseTerm(const std::string& expression, size_t& pos) {
    double value = parseFactor(expression, pos);
    while (pos < expression.length() && (expression[pos] == '*' || expression[pos] == '/')) {
        char op = expression[pos++];
        double factor = parseFactor(expression, pos);
        if (op == '*') {
            value *= factor;
        } else {
            if (factor == 0) {
                throw std::runtime_error("Division by zero");
            }
            value /= factor;
        }
    }
    return value;
}

double parseFactor(const std::string& expression, size_t& pos) {
    if (std::isdigit(expression[pos])) {
        size_t start = pos;
        while (pos < expression.length() && std::isdigit(expression[pos])) {
            pos++;
        }
        return std::stod(expression.substr(start, pos - start));
    } else if (expression[pos] == '(') {
        pos++;
        double value = parseExpression(expression, pos);
        if (expression[pos] != ')') {
            throw std::runtime_error("Mismatched parentheses");
        }
        pos++;
        return value;
    } else {
        throw std::runtime_error("Invalid character in expression");
    }
}

int main() {
    std::cout << "Simple Command-Line Calculator" << std::endl;
    std::cout << "Enter a mathematical expression (or 'quit' to exit):" << std::endl;

    while (true) {
        std::string input;
        std::getline(std::cin, input);

        if (input == "quit") {
            break;
        }

        try {
            double result = evaluateExpression(input);
            std::cout << "Result: " << result << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }

    return 0;
}