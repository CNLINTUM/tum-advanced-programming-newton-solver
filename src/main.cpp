#include "NewtonRaphsonSolver.h"
#include "Polynomial.h"
#include <cassert>
#include <array>
#include <iostream>
#include <string>

#define MAX_TERMS 20 // Define the maximum number of terms in the polynomial

// Template function to get validated user input,T: The data type of the input (e.g., int, double, etc.)
template <typename T>
T getValidatedInput(const std::string &prompt,
                    const std::string &error_message) {
    T value;

    while (true) {
        std::cout << prompt;
        std::cin >> value;
         // Check if the input is valid
        if (std::cin.fail() || std::cin.peek() != '\n') {
            std::cin.clear();
            std::cin.ignore(1000, '\n');// Discard invalid input
            std::cerr << error_message << std::endl;
        } else {
            break;
        }
    }
    return value;
}

// create nested function f(x) in x^n * f(x) term,type: The type of function (e.g., "sin", "cos", "exp", etc.)
// Returns a unique pointer to the created function object
std::unique_ptr<Function> createFunction(const std::string &type) {
    if (type == "none")
        return nullptr;
    if (type == "sin")
        return std::make_unique<TrigFunction>("sin");
    if (type == "cos")
        return std::make_unique<TrigFunction>("cos");
    if (type == "tan")
        return std::make_unique<TrigFunction>("tan");
    if (type == "sec")
        return std::make_unique<TrigFunction>("sec");
    if (type == "cosec")
        return std::make_unique<TrigFunction>("cosec");
    if (type == "cot")
        return std::make_unique<TrigFunction>("cot");
    if (type == "exp")
        return std::make_unique<ExponentialFunction>();
    if (type == "log")
        return std::make_unique<LogarithmicFunction>();
    // Handle invalid function type
    std::cerr << "Invalid function type: " << type << std::endl;
    throw std::invalid_argument("Unsupported function type: " + type);
}

int main() {
    std::array<Term, MAX_TERMS> terms;
    // Prompt user for the number of terms in the polynomial
    int term_count = getValidatedInput<int>(
        "Enter the number of terms in the polynomial (max " + std::to_string(MAX_TERMS) + "): ",
        "Invalid input. Please enter a positive integer.");
    while (term_count <= 0 || term_count > MAX_TERMS) {
        std::cerr << "Number of terms must be between 1 and " << MAX_TERMS << ". Please try again." << std::endl;
        term_count = getValidatedInput<int>(
            "Enter the number of terms in the polynomial: ",
            "Invalid input. Please enter a positive integer.");
    }

    for (int i = 0; i < term_count; ++i) {
        double coef = getValidatedInput<double>(
            "Coefficient of term " + std::to_string(i + 1) + ": ",
            "Invalid input. Please enter a valid number.");

        double expo = getValidatedInput<double>(
            "Exponent of term " + std::to_string(i + 1) + ": ",
            "Invalid input. Please enter a valid number.");
        std::unique_ptr<Function> func = nullptr;
        while (true) {
            try {
                std::string function_type;
                std::cout << "Function type for term " << i + 1 << " (none/sin/cos/tan/sec/cosec/cot/exp/log): ";
                std::cin >> function_type;

                if (function_type == "none") {
                    func = nullptr;
                } else {
                    func = createFunction(function_type);
                }
                break;
            }catch (const std::invalid_argument &e) {
                std::cerr << "Invalid function type: " << e.what() << ". Please try again." << std::endl;
            }
        }
        terms[i] = Term(coef, expo, std::move(func));
    }
        // Display the polynomial for confirmation
        std::cout << "Polynomial: ";
        for (int i = 0; i < term_count; ++i) {
            if (i > 0)
                std::cout << " + ";
            std::cout << terms[i].getCoefficient() << "x^"
                      << terms[i].getExponent();
            if (terms[i].getNestedFunction() != "none") {
                std::cout << "*" << terms[i].getNestedFunction();
            }
        }
        std::cout << std::endl;
        // Confirm the polynomial with the user
        char confirmation;
        std::cout << "Is this the equation you expected? (y/n): ";
        std::cin >> confirmation;
        if (confirmation != 'y' && confirmation != 'Y') {
            return 1;
        }

    // Create the polynomial object with the terms
    // Polynomial polynomial(std::move(terms));
    Polynomial polynomial(std::move(terms), term_count);
    // Create the Newton-Raphson solver with the polynomial
    NewtonRaphsonSolver solver(std::move(polynomial));
    // Get initial guess for the root from the user 
    double guess = getValidatedInput<double>(
        "Enter the initial guess for the root: ",
        "Invalid input. Please enter a valid number.");
    // Get tolerance for convergence from the user
    double tolerance = getValidatedInput<double>(
        "Enter the tolerance for convergence: ",
        "Invalid input. Please enter a positive number.");
    while (tolerance <= 0) {
        std::cerr << "Tolerance must be a positive number. Please try again."
                  << std::endl;
        tolerance = getValidatedInput<double>(
            "Enter the tolerance for convergence: ",
            "Invalid input. Please enter a positive number.");
    }
    // Get maximum iterations for convergence from the user
    int max_iterations = getValidatedInput<int>(
        "Enter the maximum number of iterations: ",
        "Invalid input. Please enter a positive integer.");
    while (max_iterations <= 0) {
        std::cerr << "Maximum iterations must be a positive integer. Please "
                     "try again."
                  << std::endl;
        max_iterations = getValidatedInput<int>(
            "Enter the maximum number of iterations: ",
            "Invalid input. Please enter a positive integer.");
    }
     // Configure the solver with user inputs
    solver.setInitialGuess(guess);
    solver.setTolerance(tolerance);
    solver.setMaxIterations(max_iterations);

    // Solve the polynomial for its root
    double root = solver.solve();
    std::cout << "The approximate root of the polynomial is: " << root
              << std::endl;

    return 0;
}
