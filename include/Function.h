#pragma once
#ifndef FUNCTION_H
#define FUNCTION_H

#include <string>
#include <cmath>
#include <stdexcept>

class Function {
  public:
    virtual ~Function() = default;
    virtual double evaluate(double x) const = 0;   // compute the function value
    virtual double derivative(double x) const = 0; // compute the derivative
    virtual std::string getType() const = 0; // return the function type name
};

enum class TrigType { Sin, Cos, Tan, Sec, Csc, Cot };

class TrigFunction : public Function {
  private:
    TrigType type; // trigonometric function type: "sin", "cos", "tan", "sec", "cot"
  public:
    explicit TrigFunction(TrigType trig_type);
    explicit TrigFunction(const std::string &func_type);
    double evaluate(double x) const override;
    double derivative(double x) const override;
    std::string getType() const override;
};

class ExponentialFunction : public Function {
  public:
    double evaluate(double x) const override;
    double derivative(double x) const override;
    std::string getType() const override;
};

class LogarithmicFunction : public Function {
  public:
    //double evaluate(double x) const override;
    inline double evaluate(double x) const {
    if (x <= 0)
        throw std::domain_error("log(x) is undefined for x <= 0");
    return std::log(x);
    }
    double derivative(double x) const override;
    std::string getType() const override;
};

#endif /* FUNCTION_H */
