#pragma once
#ifndef TERM_H
#define TERM_H

#include "Function.h"
#include <memory>

class Term {
  private:
    double coefficient;
    double exponent;
    std::unique_ptr<Function>
        nested_function; // the f(x) in the x^n * f(x) term

  public:
    Term();
    Term(double coef, double exp, std::unique_ptr<Function> func = nullptr);
    Term(Term &&) noexcept;
    Term &operator=(Term &&) noexcept;
    Term(const Term &) = delete;            // disable copy constructor
    Term &operator=(const Term &) = delete; // disable copy assignment
    ~Term() = default; // unique_ptr handles memory management
    double evaluate(double x) const;
    double derivative(double x) const;
    double getCoefficient() const;
    double getExponent() const;
    std::string getNestedFunction() const;
};

#endif /* TERM_H */
