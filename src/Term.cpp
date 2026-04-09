#include "Term.h"
#include <cmath>

Term::Term() : coefficient(0.0), exponent(0.0), nested_function(nullptr) {}

Term::Term(double coef, double exp, std::unique_ptr<Function> func)
    : coefficient(coef), exponent(exp), nested_function(std::move(func)) {}

Term::Term(Term &&other) noexcept
    : coefficient(other.coefficient), exponent(other.exponent),
      nested_function(std::move(other.nested_function)) {}

Term &Term::operator=(Term &&other) noexcept {
    if (this != &other) {
        coefficient = other.coefficient;
        exponent = other.exponent;
        nested_function = std::move(other.nested_function);
    }
    return *this;
}

double Term::evaluate(double x) const {
    double base = std::pow(x, exponent);
    if (nested_function) {
        return coefficient * base *
               nested_function->evaluate(x); // coef * x^n * f(x)
    }
    return coefficient * base; // coef * x^n
}

double Term::derivative(double x) const {
    double base = std::pow(x, exponent);
    double base_derivative =
        exponent * std::pow(x, exponent - 1); // Power rule: d(x^n)/dx = n * x^(n-1)
    if (nested_function) {
        // derivative multiplication rule：f'(x) = coef * [base' * nested + base
        // * nested']
        return coefficient * (base_derivative * nested_function->evaluate(x) +
                              base * nested_function->derivative(x));
    }
    return coefficient * base_derivative;// For terms without nested functions
}

double Term::getCoefficient() const { return coefficient; }

double Term::getExponent() const { return exponent; }

std::string Term::getNestedFunction() const {
    return nested_function ? nested_function->getType() : "none";
}
