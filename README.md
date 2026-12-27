# cpp-linear-algebra

A linear algebra library in C++ written from scratch. Work in progress.

## Features
- `Vector3`: add, subtract, scale, dot, cross, length, angle, normalize
- Interactive menu program
- Assert-based tests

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

## Roadmap
- Matrix class, Gaussian elimination, determinant, inverse, LU
- 3D software renderer