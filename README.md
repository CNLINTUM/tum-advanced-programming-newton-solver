# Newton-Raphson Solver

## Overview

This project implements a Newton-Raphson method to numerically solve polynomial equations in which the terms seperated by addition/subtraction are of form **a_n(x^n)f_n(x)**, where `f_n(x)={sin(x), cos(x), tan(x), sec(x), cosec(x), cot(x), exp(x), log(x)}` and **a_n** and **n** are real numbers. 

The solver allows users to input a polynomial equation, an initial guess, a tolerance level, and the maximum number of iterations to approximate the root of the equation.

---

## Overall Features

- Solves polynomial equations of the form:

  \[
  P(x) = a_nx^nf_n(x) + a_{n-1}x^{n-1}f_{n-1}(x) + \dots + a_1xf(x) + a_0 = 0
  \]
  
- Where:
  - \(a_n\): Coefficients (real numbers).
  - \(x^n\): Polynomial terms with real-valued exponents.
  - \(f_n(x)\): Supported functions, including \(\sin(x)\), \(\cos(x)\), \(\tan(x)\), \(\sec(x)\), \(\csc(x)\), \(\cot(x)\), \(e^x\), and \(\log(x)\).


- Supports user-defined:
  - Coefficients (\(a_n\)) and exponents (\(n\)) for each term.
  - Initial guess for the root.
  - Tolerance for convergence.
  - Maximum number of iterations.

- Prints the approximate root of the equation.

- Includes unit tests to validate correctness by comparing against known solutions.

---

## Sprint 2: Enhancements and Object-Oriented Design

### **Overview of Sprint 1**
In Sprint 1, the implementation was limited to solving simple single-variable polynomial equations of the form:

\[
P(x) = a_nx^n + a_{n-1}x^{n-1} + \dots + a_1x + a_0 = 0
\]

Key features of Sprint 1:
- The polynomial was represented as a collection of coefficients and exponents.
- The program relied on direct mathematical operations to compute the values of \(P(x)\) and its derivative \(P'(x)\).
- It could only solve equations without nested functions (e.g., no trigonometric, exponential, or logarithmic terms).

---

### **Enhancements in Sprint 2**
Sprint 2 introduces significant advancements by extending the solver to handle **complex polynomials**. Each term can now include a nested function \(f(x)\), allowing the solver to work with expressions of the form:

\[
P(x) = \sum_{i=1}^{m} a_i x^{n_i} f_i(x)
\]

Where:
- \(a_i\): Coefficient of the \(i\)-th term.
- \(n_i\): Exponent of the \(i\)-th term.
- \(f_i(x)\): Nested function, which can be any of the following:
  - Trigonometric: `sin(x)`, `cos(x)`, `tan(x)`, `sec(x)`, `cosec(x)`, `cot(x)`
  - Exponential: `e^x`
  - Logarithmic: `log(x)`
  - None: When there is no nested function.

---

### **Object-Oriented Design**

To achieve this functionality, we refactored the codebase with an object-oriented design approach. Key components:

#### **1. `Function` Class Hierarchy**
- **Abstract Base Class (`Function`)**: Represents a general mathematical function \(f(x)\) and provides a common interface:
  - `evaluate(double x)`: Computes \(f(x)\).
  - `derivative(double x)`: Computes \(f'(x)\).
  - `getType()`: Returns the function type as a string.
  
- **Concrete Subclasses**:
  - `TrigFunction`: Supports trigonometric functions like `sin(x)` and `cos(x)`.
  - `ExponentialFunction`: Supports the exponential function \(e^x\).
  - `LogarithmicFunction`: Supports the natural logarithm \(log(x)\).

#### **2. `Term` Class**
Each term in the polynomial is represented as a `Term` object. It encapsulates:
- The coefficient \(a\).
- The exponent \(n\).
- A `Function` object (managed using `std::unique_ptr`) for the nested function \(f(x)\).
  
The `Term` class is responsible for:
- Evaluating the value of \(a \cdot x^n \cdot f(x)\) at a given \(x\).
- Computing the derivative using the product rule.

#### **3. `Polynomial` Class**
The `Polynomial` class aggregates multiple `Term` objects, representing the overall polynomial. It supports:
- Evaluation of \(P(x)\) at a given \(x\).
- Calculation of the derivative \(P'(x)\).

#### **4. `NewtonRaphsonSolver` Class**
The `NewtonRaphsonSolver` class remains the core solver. It has been adapted to:
- Work with the enhanced `Polynomial` class.
- Use the Newton-Raphson method to compute roots for complex polynomials.

---

## Getting Started

### Prerequisites

- A C++ compiler supporting **C++11** or higher.
- [CMake](https://cmake.org/) to configure and build the project.

---

### Building the Project

1. Clone the repository to your local machine.
   ```bash
   git clone git@gitlab.lrz.de:advprog2024/49.git
   cd NewtonRaphsonSolver
   ```

2. Create a `build` directory and navigate into it.
   ```bash
   mkdir build
   cd build
   ```

3. Run CMake to configure the project.
   ```bash
   cmake ..
   ```

4. Build the project using `make`.
   ```bash
   make
   ```

---

### Running the Program

1. Run the compiled executable.
   ```bash
   ./NewtonRaphsonSolver
   ```

2. Follow the prompts to input:
   - The number of terms in the polynomial.
   - Coefficients and exponents for each term.
   - Initial guess for the root.
   - Tolerance for convergence.
   - Maximum number of iterations.

3. The program will compute and display the approximate root of the polynomial equation.

---

## Input Validation

The program includes robust input validation to handle potential invalid inputs and ensure the correctness of user-provided data. 

### Features of Input Validation:

1. **Non-Negative Integer Check**:
   - Inputs such as the number of terms and maximum iterations are validated to ensure they are non-negative integers.
   - Example:
     - If a user inputs `-3` for the number of terms, the program will reject it and prompt for a valid input.

2. **Real Number Validation**:
   - Inputs like coefficients, initial guesses, and tolerance values are validated to ensure they are valid real numbers.
   - Invalid formats (e.g., `abc` or `5.2.3`) will trigger an error message and require re-entry.

3. **Range Enforcement**:
   - Certain inputs must meet specific range constraints:
     - **Tolerance**:
       - Must be a positive real number (e.g., `0.0001` is valid; `-0.1` is invalid).
     - **Maximum Iterations**:
       - Must be greater than zero (e.g., `100` is valid; `0` or negative values are invalid).

4. **Function-Specific Validation**:
   - For certain functions like \(\log(x)\), the input \(x\) must satisfy specific domain requirements:
     - **Logarithmic Function (\(\log(x)\))**:
       - \(x > 0\). Any invalid input will result in a domain error.
     - **Trigonometric Functions**:
       - Handles undefined cases like \(\tan(\pi/2)\) gracefully by providing appropriate error handling.
       
### Example of Handling Invalid Input:

Suppose the user mistakenly enters invalid values during input:

```plaintext
Enter the number of terms in the polynomial: -3
Invalid input. Please enter a non-negative integer.
Enter the number of terms in the polynomial: abc
Invalid input. Please enter a non-negative integer.
Enter the number of terms in the polynomial: 3
```

The program will prompt the user to re-enter the value until a valid input is provided.

By incorporating these checks, the program ensures smooth and reliable operation even when faced with erroneous user inputs.

---

### Example

To solve the equation:

\[
1*x^3*sin(x)+-1*x^0*exp(x)
\]

**Input example:**

```plaintext
Enter the number of terms in the polynomial: 2
Coefficient of term 1: 1
Exponent of term 1: 3
Function type for term 1 (none/sin/cos/tan/sec/cosec/cot/exp/log): sin
Coefficient of term 2: -1
Exponent of term 2: 0
Function type for term 2 (none/sin/cos/tan/sec/cosec/cot/exp/log): exp
Polynomial: 1x^3*sin(x) + -1x^0*e^x
Is this the equation you expected? (y/n): y
Enter the initial guess for the root: -3
Enter the tolerance for convergence: 0.0001
Enter the maximum number of iterations: 100
```

**Output example:**

```plaintext
Solution converged after 4 iterations.
The approximate root of the polynomial is: -3.1402
```

---

## Testing

The project includes unit tests to verify the correctness and reliability of the solver.

### Running Tests

1. Run the test with CTest from the `build` directory :
   ```bash
   ctest
   ```

2. If all tests pass, you will see the output as follows, otherwise an assertion error will indicate the issue:
   ```
   100% tests passed, 0 tests failed out of 1
   ```

3. View detailed output for the tests: If you want more detailed output to see the progress or failure reasons, use the `-V` option:
   ```bash
   ctest -V
   ```

---

## Project Structure

```
NewtonRaphsonSolver/
├── include/                    # Header files
│   ├── Polynomial.h            # Polynomial class declaration
│   ├── NewtonRaphsonSolver.h   # Solver class declaration
├── src/                        # Source files
│   ├── Polynomial.cpp          # Polynomial class implementation
│   ├── NewtonRaphsonSolver.cpp # Solver implementation
│   ├── Term.cpp                # Term class implementation
│   ├── Function.cpp            # Mathematical functions implementation
│   ├── main.cpp                # Main program
├── tests/                      # Unit tests
│   ├── test_polynomial.cpp     # Polynomial test case
├── CMakeLists.txt              # CMake configuration
├── README.md                   # Project documentation
```

---

## Limitations

- **Exponent Restrictions**:
  - The program supports polynomial terms with real-valued exponents, but only in combination with supported functions (\(f(x)\)).
  - Equations purely based on complex exponents are not handled.

- **Complex Roots**:
  - The solver only supports real roots. Complex roots are not approximated.

- **Edge Cases**:
  - The Newton-Raphson method may fail for:
    - Flat derivatives (\(f'(x) \approx 0\)).
    - Equations with multiple roots close to each other.
    - Discontinuous functions (e.g., \(\tan(x)\) at \(\pi/2\)).

- **New Function Types**:
  - Adding new function types (e.g., \(\arcsin(x)\), or user-defined functions) requires extending the `Function` hierarchy and modifying related classes manually.
