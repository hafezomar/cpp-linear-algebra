# cpp-linear-algebra

A linear algebra library in C++17, written from scratch
with no external math libraries. Work in progress.

## Features
- `Vector3`: add, subtract, scale, dot, cross, length,
  angle, normalize, comparison
- `Matrix`: element access, add, comparison
- Exceptions for invalid input (zero vectors, bad indices,
  size mismatches)
- Interactive vector calculator with input validation

## Build and run
```
g++ -std=c++17 src/main.cpp -o main
./main
```

## Tests
```
g++ -std=c++17 tests/tests.cpp -o run_tests
./run_tests
```

## Design notes
- Matrices are stored row by row in one contiguous vector
- Floating-point values are compared with a tolerance
- `length` uses `std::hypot` to avoid overflow

## Roadmap
- [ ] Transpose and multiplication
- [ ] Gaussian elimination, determinant, inverse, LU
- [ ] 3D software renderer