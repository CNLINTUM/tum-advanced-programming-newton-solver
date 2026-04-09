# Performance Analysis and Optimization

## 1. gprof

We tried using `gprof` to analyze the program's execution time. However, due to the lack of sufficiently challenging test cases, the profiling output did not accumulate meaningful analysis results. Instead, it displayed:

```
Each sample counts as 0.01 seconds.  no time accumulated
```

From the output, We could only observe that the most frequently called functions were the iterators of `std::vector` and `std::unique_ptr`. Based on our test results and observations, `gprof` seemed to have failed to provide useful profiling information, and even after searching for and trying different type of solutions, We could not resolve this issue. Therefore, We switched to using `valgrind` for performance analysis instead.

## 2. valgrind

Due to issues with using gprof, we switched to Valgrind. Its Callgrind tool is primarily used for performance profiling, and the analysis results are visualized through KCachegrind, providing a clear display of call graphs and performance data. This helps us better understand the performance bottlenecks and optimization opportunities in the code.

After running the following test case, we obtained the performance visualization results shown below. 

Test Case：
\[
5x^{4.5} \cdot \sin(x) + 3x^{3.7} \cdot \cos(x) + 2x^{5.3} \cdot \tan(x) + 1.5x^6 \cdot \sec(x) + 4x^{7.2} \cdot \cosec(x) + 2.8x^8 \cdot \cot(x) + 3.6x^9 \cdot e^x + 6x^2
\]

![alt text](image-1.png)

We found that the most time-consuming operation is the calculation of derivatives, which aligns with our expectations regarding computational complexity. Looking at more fundamental functions, it can be observed that the operations on the `std::unique_ptr` pointing to `nested_function` incur the largest performance cost (including the `operator ->()`  and `operator bool()`, etc.). Based on the knowledge we've gained, there is no way to optimize these operations. Therefore, based on the content from Lecture 11, we analyzed our code and identified the following potential performance optimization measures, which will be analyzed one by one in the next sections.

## 3. reduce the usage of trigonometric functions in STL

We noticed that the use of trigonometric functions in STL can be a performance bottleneck. To improve efficiency, we made some efforts to replace these operations by reusing the cached calculation result. Since the trigonometric functions besides `sin` and `cos` can be derived from `sin` and `cos`, once we have calculated `sin` and `cos`, we can cache the result and then derive other trigonometric functions.

To achieve this, we tried to add mutable variables to the class `Polynomial` to store the cached results of `sin` and `cos`. However, we cannot quantify the performance improvement, since this method will also introduce additional usage of pointer to the `Polynomial` class, which may lead to a performance degradation. Despite this, we still want to put it here for completeness of performance optimization.

- Modified `Polynomial.h`:

```cpp
#pragma once
#include "Term.h"
#include <vector>

class Polynomial {
public:
    explicit Polynomial(std::vector<Term>&& terms);

    double evaluate(double x) const;
    double derivative(double x) const;

    // new: cache for sin and cos
    void setCacheForX(double x);
    double getSin() const;
    double getCos() const;

private:
    std::vector<Term> terms;

    mutable double cached_x;
    mutable double cached_sin;
    mutable double cached_cos;
    mutable bool cache_valid;  // is the cache valid?
};
```
- Implementation of `setCacheForX`, called before evaluating or deriving:

```cpp
void Polynomial::setCacheForX(double x) const {
    if (!cache_valid || cached_x != x) {
        // if cached_x is not equal to x or cache is invalid, recalculate
        cached_x = x;
        cached_sin = std::sin(x);
        cached_cos = std::cos(x);
        cache_valid = true;
    }
}
```

- Modified `TrigFunction` class, introduce a new private member variable `polynomial` to store the polynomial:

```cpp
TrigFunction::TrigFunction(const std::string &func_type, const Polynomial* poly)
    : type(func_type), polynomial(poly) {}

double TrigFunction::evaluate(double x) const {
    // use the cached sin and cos values in polynomial to evaluate trig functions
    if (type == "sin") {
        return polynomial->getSin(); // use the cached sin(x)
    } else if (type == "cos") {
        return polynomial->getCos(); // use the cached cos(x)
    } else if (type == "tan") {
        return polynomial->getSin() / polynomial->getCos(); // tan(x) = sin(x) / cos(x)
    } else if (type == "sec") {
        return 1 / polynomial->getCos(); // sec(x) = 1 / cos(x)
    } else if (type == "cosec") {
        return 1 / polynomial->getSin(); // cosec(x) = 1 / sin(x)
    } else if (type == "cot") {
        return polynomial->getCos() / polynomial->getSin(); // cot(x) = cos(x) / sin(x)
    } else {
        throw std::invalid_argument("Unsupported trig function: " + type);
    }
}

double TrigFunction::derivative(double x) const {
    if (type == "sin") {
        return polynomial->getCos(); // sin'(x) = cos(x)
    } else if (type == "cos") {
        return -polynomial->getSin(); // cos'(x) = -sin(x)
    } else if (type == "tan") {
        return 1 / (polynomial->getCos() * polynomial->getCos()); // tan'(x) = 1 / cos^2(x)
    } else if (type == "sec") {
        return polynomial->getSin() / (polynomial->getCos() * polynomial->getCos()); // sec'(x) = sin(x) / cos^2(x)
    } else if (type == "cosec") {
        return -polynomial->getCos() / (polynomial->getSin() * polynomial->getSin()); // cosec'(x) = -cos(x) / sin^2(x)
    } else if (type == "cot") {
        return -1 / (polynomial->getSin() * polynomial->getSin()); // cot'(x) = -1 / sin^2(x)
    } else {
        throw std::invalid_argument("Unsupported trig function: " + type);
    }
}
```

## 4. std::vector to std::array
# Performance Analysis Report for Polynomial Solver

This report compares the performance of the program **before** and **after** optimization by replacing `std::vector` with `std::array`.

---

## **Callgrind Output Summary**

### **1. Total Instructions**

| Metric               | Before Optimization | After Optimization |
|----------------------|----------------------|--------------------|
| Total Instructions   | 372,667              | 438,308            |

- **Observation**:  
  The optimized version executed **65,641 more instructions** than the unoptimized version, indicating an increase in execution complexity.

---

### **2. Function Performance Comparison**

| Function                         | Instructions (Before) | Instructions (After) | Difference |
|----------------------------------|-----------------------|----------------------|------------|
| `pow`                            | 35,256 (9.46%)        | 61,716 (14.08%)      | +26,460    |
---
as shown in the image.
![alt text](compare1.png)
## **Analysis and Explanation**

1. **Total Instructions Increased**  
   Despite optimization efforts, the total number of instructions increased significantly in the optimized version.

2. **Function-Specific Observations**:
   - The **`pow`** function saw a sharp increase in instruction count from **35,256** to **61,716**. This might indicate:
     - More frequent calls to `pow`, or
     - Additional complexity within expressions using `pow`.
   - New instructions appeared in **`Term::derivative`** and **`Term::evaluate`** after optimization, indicating changes in function behavior or increased calls to these methods.

3. **Potential Causes**:
   - **Memory Access** Overhead: Switching to `std::array` may have introduced overhead related to array size constraints or lack of dynamic resizing.
   - **Redundant Computations**: Functions such as `pow` may be called repeatedly without caching intermediate results.

---

## **Possible Solutions**

1. **Analyze Call Trees**  
   Use **kcachegrind** to compare call trees between both versions. Focus on:
   - `pow`, `Term::evaluate`, and `Term::derivative`.
   - Identify redundant calls and expensive computations.

2. **Optimize Critical Functions**  
   - Cache results for repeated calls to functions like `pow`.
   - Review the frequency and complexity of function calls, especially in polynomial evaluations.


---

## **Next Steps**
1. Use the following commands to analyze performance:
   ```bash
   valgrind --tool=callgrind ./NewtonRaphsonSolver
   callgrind_annotate callgrind.out.<PID> > output.txt

## 5. inline functions
We applied inline optimizations in two key locations:

- Polynomial.h: Marked evaluate(double x) const as inline and removed its corresponding implementation in Polynomial.cpp to avoid redefinition.

- Function.h: Marked LogarithmicFunction::evaluate(double x) const as inline and removed its corresponding implementation in Function.cpp to prevent duplication.

### 5.1 Memory Check

After applying these inline optimizations, we used Valgrind's memcheck tool to ensure that no memory leaks were introduced:
```bash
valgrind --tool=memcheck ./NewtonRaphsonSolver
```

As seen in inline_1.png, the program showed no memory leaks, indicating that the inline modifications did not cause any unintended memory management issues.

### 5.2 Inline Success Verification

To verify whether the inline functions were actually inlined, we analyzed the results using KCachegrind:
```bash
kcachegrind callgrind.out.31952  # Before inlining
kcachegrind callgrind.out.32433  # After inlining
```

As shown in inline_2.png:

Polynomial::evaluate(double) const still appeared as a standalone function, indicating that this inline attempt was unsuccessful.

LogarithmicFunction::evaluate(double) const disappeared from the function list, confirming that it was successfully inlined.

### 5.3 Performance Impact

We used valgrind --tool=callgrind to analyze instruction counts before and after inlining.

Before Inlining
```bash
valgrind --tool=callgrind ./NewtonRaphsonSolver
```

As shown in inline_3.png, the total instruction count was 2,674,124.

After Inlining
```bash
valgrind --tool=callgrind ./NewtonRaphsonSolver
```

As shown in inline_4.png, the total instruction count was reduced to 2,641,118, saving 33,006 instructions.

This corresponds to an approximate 1.23% reduction in total instruction execution. Although only one of the two inline optimizations succeeded, this reduction confirms that inlining effectively eliminated some function call overhead, leading to improved performance.

### 5.4 Conclusion

- The inline attempt for Polynomial::evaluate() did not succeed, likely due to compiler optimization constraints or the function's complexity.

- The inline attempt for LogarithmicFunction::evaluate() succeeded, reducing total instruction count.

- The overall instruction count decreased by 1.23%, demonstrating that even a single successful inlining can provide measurable performance benefits.

These results highlight the importance of selective and strategic function inlining in performance optimization, particularly for computationally intensive applications.

