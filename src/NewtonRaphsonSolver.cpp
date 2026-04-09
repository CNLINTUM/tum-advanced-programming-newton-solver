#include "NewtonRaphsonSolver.h"
#include <cmath>
#include <iostream>
#include <string>

NewtonRaphsonSolver::NewtonRaphsonSolver(Polynomial &&_polynomial)
    : polynomial(std::move(_polynomial)), initial_guess(0.0), tolerance(1e-6),
      max_iterations(100) {}

void NewtonRaphsonSolver::setInitialGuess(double guess) {
    initial_guess = guess;
}

void NewtonRaphsonSolver::setTolerance(double tol) { tolerance = tol; }

void NewtonRaphsonSolver::setMaxIterations(int max_iter) {
    max_iterations = max_iter;
}

double NewtonRaphsonSolver::solve() {
    // Set the initial guess for the root
    double x = initial_guess;
    bool contains_log_function = polynomial.hasLogFunction();
    // Perform iterations up to the maximum allowed
    for (int i = 0; i < max_iterations; ++i) {
        // Evaluate the polynomial and its derivative at the current guess
        double f_x = polynomial.evaluate(x);
        double f_prime_x = polynomial.derivative(x);

        // Check if the derivative is too small to continue
        // Prevent division by zero or numerical instability
        if (std::abs(f_prime_x) < tolerance) {
            throw std::runtime_error(
                "Derivative too small, unable to proceed.");
        }

        // Compute the next guess using the Newton-Raphson formula
        double new_x = x - f_x / f_prime_x;

        // prevent x from in invalid domian ex. log(x),x<0
        if (contains_log_function && new_x <= 0){
            std::cerr << "Warning: x has become too small or negative (x = " << new_x << "). Resetting x to a safe value.\n";
            new_x = (x + initial_guess) / 2.0; 
        }

        // Check for convergence by comparing the difference between guesses
        if (std::abs(new_x - x) < tolerance) {
            std::cout << "Solution converged after " << i + 1 << " iterations."
                      << std::endl;
            return new_x; // Return the converged solution
        }

        // Update the guess for the next iteration
        x = new_x;
    }

    // If the maximum iterations are reached without convergence, issue a
    // warning
    std::cerr << "Max iterations reached without convergence" << std::endl;
    return x; // Return the last computed value as the best estimate
}
