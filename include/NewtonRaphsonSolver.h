#pragma once
#ifndef NEWTON_RAPHSON_SOLVER_H
#define NEWTON_RAPHSON_SOLVER_H

#include "Polynomial.h"

class NewtonRaphsonSolver {
  public:
    explicit NewtonRaphsonSolver(Polynomial &&_polynomial);
    void setInitialGuess(double guess);
    void setTolerance(double tolerance);
    void setMaxIterations(int max_iterations);
    double solve();

  private:
    Polynomial polynomial;
    double initial_guess;
    double tolerance;
    int max_iterations;
};

#endif /* NEWTON_RAPHSON_SOLVER_H */
