#include "Polynomial.h"
#include <cmath>
#include <stdexcept>

// Constructor: Initializes the polynomial with a vector of terms
// Polynomial::Polynomial(std::vector<Term> terms) : terms(std::move(terms)) {}
Polynomial::Polynomial(std::array<Term, MAX_TERMS> &&terms, std::size_t count)
    : terms(std::move(terms)), term_count(count) {
    if (term_count > MAX_TERMS) {
        throw std::out_of_range("Number of terms exceeds the maximum allowed terms");
    }
}


// evaluate method: Computes the value of the polynomial at a given x
//double Polynomial::evaluate(double x) const {
//    double result = 0.0;
    // Iterate over each term in the polynomial and add its evaluated value to the result
//    for (const auto &term : terms) {
//        result += term.evaluate(x);
//    }
//    return result;// Returns the computed polynomial value at x
//}

// derivative method: Computes the derivative of the polynomial at a given x
double Polynomial::derivative(double x) const {
    double result = 0.0;
    // Iterate over each term in the polynomial and add its derivative value to the result
    for (const auto &term : terms) {
        result += term.derivative(x);
    }
    return result;// Returns the computed derivative value at x
}
// hasLogFunction method: Checks if the polynomial contains a log(x) function
bool Polynomial::hasLogFunction() const {
    for (const Term& term : terms) {
        if (term.getNestedFunction() == "log(x)") {
            return true;  
        }
    }
    return false;  
}

