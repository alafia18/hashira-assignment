# hashira-assignment
# Polynomial Roots Solver

This program solves for the coefficients of a polynomial given its roots in different number bases. It reads input from a JSON file, converts the roots to decimal, and calculates the polynomial equation.

## Features

- Reads polynomial root data from a JSON file
- Supports roots in different number bases (binary, decimal, etc.)
- Calculates the coefficients of the polynomial
- Verifies the polynomial by evaluating it at each root

## Requirements

- C++11 or higher
- Standard C++ libraries

## Input Format

The program expects a JSON file with the following format:

```json
{
    "keys": {
        "n": 4,
        "k": 3
    },
    "1": {
        "base": "10",
        "value": "4"
    },
    "2": {
        "base": "2",
        "value": "111"
    },
    "3": {
        "base": "10",
        "value": "12"
    },
    "6": {
        "base": "4",
        "value": "213"
    }
}
```

Where:
- `n`: The number of roots provided in the JSON
- `k`: The minimum number of roots required to solve for the coefficients (k = m + 1, where m is the degree of the polynomial)
- Each root is represented by a key-value pair where the key is the root index and the value contains:
  - `base`: The number base of the root value
  - `value`: The root value in the specified base

## How to Compile and Run

```bash
# Compile the program
g++ -std=c++11 polynomial_roots_solver.cpp -o polynomial_roots_solver

# Run the program
./polynomial_roots_solver
```

## Algorithm

The program uses the following steps to solve for the polynomial:

1. Read the JSON file and extract the root data
2. Convert each root from its specified base to decimal
3. Select the first k roots to calculate the polynomial coefficients
4. Calculate the coefficients using the binomial expansion of (x-r₁)(x-r₂)...(x-rₖ)
5. Display the resulting polynomial equation
6. Verify the polynomial by evaluating it at each root (should be zero)

## Mathematical Background

For a polynomial with roots r₁, r₂, ..., rₙ, the polynomial can be written as:

P(x) = (x-r₁)(x-r₂)...(x-rₙ)

The program expands this product to find the coefficients of the polynomial in the form:

P(x) = a₀ + a₁x + a₂x² + ... + aₙxⁿ

Where n is the degree of the polynomial (equal to the number of roots).
