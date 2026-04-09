#include "Function.h"
#include <cmath>
#include <stdexcept>
#include <string>
// Static helper function to convert a string representation of a trigonometric function 
//to the corresponding TrigType enum value
static TrigType stringToTrigType(const std::string &func_type) {
    if (func_type == "sin")   return TrigType::Sin;
    if (func_type == "cos")   return TrigType::Cos;
    if (func_type == "tan")   return TrigType::Tan;
    if (func_type == "sec")   return TrigType::Sec;
    if (func_type == "csc" || func_type == "cosec")   return TrigType::Csc;
    if (func_type == "cot")   return TrigType::Cot;
    // Throw an exception if the function type is unsupported
    throw std::invalid_argument("Unsupported trigonometric function type: " + func_type);
}
// Constructor: Initialize TrigFunction with a TrigType enum value
TrigFunction::TrigFunction(TrigType trig_type) : type(trig_type) {}
// Constructor: Initialize TrigFunction with a string representation
// Delegates to the TrigType constructor after converting the string
TrigFunction::TrigFunction(const std::string &func_type)
    : TrigFunction(stringToTrigType(func_type)) {}

// Evaluate the trigonometric function at a given x
double TrigFunction::evaluate(double x) const {
    switch (static_cast<int>(type)) {
        // Use a switch statement to determine the correct function to call
        case static_cast<int>(TrigType::Sin): return std::sin(x);
        case static_cast<int>(TrigType::Cos): return std::cos(x);
        case static_cast<int>(TrigType::Tan): return std::tan(x);
        case static_cast<int>(TrigType::Sec): return 1.0 / std::cos(x);
        case static_cast<int>(TrigType::Csc): return 1.0 / std::sin(x);
        case static_cast<int>(TrigType::Cot): return 1.0 / std::tan(x);
    }
    // Throw an exception if the TrigType is invalid
    throw std::invalid_argument("Unsupported trigonometric function");
}
// Calculate the derivative of the trigonometric function at a given x
double TrigFunction::derivative(double x) const {
     // Use a switch statement to determine the correct derivative formula
    switch (static_cast<int>(type)) {
        case static_cast<int>(TrigType::Sin): return std::cos(x);
        case static_cast<int>(TrigType::Cos): return -std::sin(x);
        case static_cast<int>(TrigType::Tan): return 1.0 / (std::cos(x) * std::cos(x));
        case static_cast<int>(TrigType::Sec): return std::sin(x) / (std::cos(x) * std::cos(x));
        case static_cast<int>(TrigType::Csc): return -std::cos(x) / (std::sin(x) * std::sin(x));
        case static_cast<int>(TrigType::Cot): return -1.0 / (std::sin(x) * std::sin(x));
    }
    // Throw an exception if the TrigType is invalid
    throw std::invalid_argument("Unsupported trigonometric function");
}
// Return the string representation of the trigonometric function type
std::string TrigFunction::getType() const {
    switch (static_cast<int>(type)) {
         // Use a switch statement to map TrigType to a string
        case static_cast<int>(TrigType::Sin): return "sin(x)";
        case static_cast<int>(TrigType::Cos): return "cos(x)";
        case static_cast<int>(TrigType::Tan): return "tan(x)";
        case static_cast<int>(TrigType::Sec): return "sec(x)";
        case static_cast<int>(TrigType::Csc): return "csc(x)";
        case static_cast<int>(TrigType::Cot): return "cot(x)";
    }
    // Throw an exception if the TrigType is invalid
    throw std::runtime_error("Invalid TrigType in getType()");
}
// ExponentialFunction: Evaluate e^x
double ExponentialFunction::evaluate(double x) const { return std::exp(x); }
// ExponentialFunction: Derivative of e^x is e^x
double ExponentialFunction::derivative(double x) const { return std::exp(x); }
// ExponentialFunction: Return the string representation
std::string ExponentialFunction::getType() const { return "e^x"; }
// LogarithmicFunction: Evaluate log(x)
// Throws a domain error if x <= 0
/*double LogarithmicFunction::evaluate(double x) const {
    if (x <= 0)
        throw std::domain_error("log(x) is undefined for x <= 0");
    return std::log(x);
}
*/
// LogarithmicFunction: Derivative of log(x) is 1/x
// Throws a domain error if x <= 0
double LogarithmicFunction::derivative(double x) const {
    if (x <= 0)
        throw std::domain_error("log(x) derivative undefined for x <= 0");
    return 1 / x;
}
// LogarithmicFunction: Return the string representation
std::string LogarithmicFunction::getType() const { return "log(x)"; }
