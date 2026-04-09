#pragma once
#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <Term.h>
#include <array>
#include <cstddef>

#define MAX_TERMS 20

class Polynomial {
  public:
    explicit Polynomial(std::array<Term, MAX_TERMS> &&terms, std::size_t term_count);
    bool hasLogFunction() const;
    Polynomial(const Polynomial &) = delete;
    Polynomial &operator=(const Polynomial &) = delete;

    Polynomial(Polynomial &&) noexcept = default;
    Polynomial &operator=(Polynomial &&) noexcept = default;

    // double evaluate(double x) const; // calculate the value of polynomial at x
    inline double evaluate(double x) const {
        double result = 0.0;
        for (const auto& term : terms) {
            result += term.evaluate(x);
        }
        return result;
    }

    double derivative(double x) const; // calculate the derivative of polynomial at x

  private:
    std::array<Term,MAX_TERMS> terms;
    std::size_t term_count;
    // std::vector<Term> terms; // x^n * f(x) form terms of the polynomial
};

#endif /* POLYNOMIAL_H */
