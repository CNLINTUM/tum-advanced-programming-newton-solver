cmake_minimum_required(VERSION 3.10)
project(NewtonRaphsonSolver)

# Set the C++ standard
set (CMAKE_CXX_STANDARD 14)

# Use gprof to analyze the performance of the program
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pg")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -pg")

# Include header files
include_directories(include)

# Source files for the main program
set(SOURCES
    src/main.cpp
    src/Polynomial.cpp
    src/Term.cpp
    src/Function.cpp
    src/NewtonRaphsonSolver.cpp
)

# Main program executable
add_executable(NewtonRaphsonSolver ${SOURCES})

# Enable testing
enable_testing()

# Test executable
add_executable(TestPolynomial
    tests/test_polynomial.cpp
    src/Polynomial.cpp
    src/Term.cpp
    src/Function.cpp
    src/NewtonRaphsonSolver.cpp
)

# Register the test with CTest
add_test(NAME TestPolynomial COMMAND TestPolynomial)
