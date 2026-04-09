#include <cassert>
#include <cmath>
#include <iostream>
#include "Polynomial.h"
#include "NewtonRaphsonSolver.h"
#define MAX_TERMS 20
int main() {
/*    // equation: 3x^3 - 16x^2 + 13x + 8 = 0 with root x1 = 4.126657, x2 = 1.608436, x3 = -0.401760
    std::vector<double> coefficients = {3, -16, 13, 8};
    std::vector<int> exponents = {3, 2, 1, 0};
    Polynomial test_polynomial(coefficients, exponents);
    NewtonRaphsonSolver solver(test_polynomial);

    solver.setInitialGuess(5.0);
    solver.setTolerance(1e-6);
    solver.setMaxIterations(1000);
    double root = solver.solve();
    assert(std::abs(root - 4.126657) < 1e-6);

    solver.setInitialGuess(2.0);
    solver.setTolerance(1e-6);
    solver.setMaxIterations(1000);
    root = solver.solve();
    assert(std::abs(root - 1.608436) < 1e-6);

    solver.setInitialGuess(0.0);
    solver.setTolerance(1e-6);
    solver.setMaxIterations(1000);
    root = solver.solve();
    assert(std::abs(root + 0.401760) < 1e-6);
*/



    // Test case for Stage 2: Equation 1x^3*sin(x) - 1x^0*e^x = 0
    std::array<Term, MAX_TERMS> terms;
    std::size_t term_count = 0;
    if (term_count < MAX_TERMS) {
        terms[term_count++] = Term(1, 3, std::make_unique<TrigFunction>("sin"));
    }// 1x^3 * sin(x)

    if (term_count < MAX_TERMS) {
        terms[term_count++] = Term(-1, 0, std::make_unique<ExponentialFunction>());
    }// -1x^0 * e^x

    Polynomial test_polynomial(std::move(terms), term_count);
    NewtonRaphsonSolver solver(std::move(test_polynomial));

    // First test: Root near -3
    solver.setInitialGuess(-3.0);
    solver.setTolerance(1e-4);
    solver.setMaxIterations(100);
    double root = solver.solve();
    std::cout << "Root 1: " << root << std::endl;
    assert(std::abs(root - (-3.1402)) < 1e-4); // Expected root: -3.1402

    // Second test: Test behavior for different initial guesses
    solver.setInitialGuess(-1.0);
    root = solver.solve();
    std::cout << "Root 2: " << root << std::endl;
    
    // Ensure the result makes sense (e.g., convergence is achieved)
    assert(std::isfinite(root));   
     
    return 0;
}
