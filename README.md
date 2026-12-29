# cpp-linear-algebra

A linear algebra library in C++17, written from scratch
with no external math libraries. Work in progress.

## Features
- `Vector3`: add, subtract, scale, dot, cross, length,
  angle, normalize, tolerance-based comparison
- `Matrix`: construction (empty or from values), element access,
  add, multiply, transpose, row swapping, tolerance-based
  comparison, print
- Linear systems: `solve(b)` using Gaussian elimination with
  partial pivoting and a scaled singularity check
- `determinant()` using elimination with row-swap sign tracking
- Exceptions for invalid input (zero vectors, bad indices,
  size mismatches, singular or nearly singular matrices)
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
- Matrices are stored row by row in one contiguous `std::vector<double>`;
  `index(i, j)` checks bounds and throws `std::out_of_range`
- Two named tolerances: `equalityTolerance` (`1e-9`) for element
  comparisons, and `pivotTolerance` (`1e-12`) scaled by the matrix's
  largest magnitude for singularity checks
- Partial pivoting picks the largest-magnitude pivot in the current
  column to limit rounding error
- `length` uses `std::hypot` to avoid overflow; `angle` uses
  `std::atan2(cross.length(), dot)` for stability near 0 and 180 degrees
- Header-only library in `include/`; the interactive CLI is a demo

## Roadmap
- [x] Transpose and multiplication
- [x] Gaussian elimination with partial pivoting
- [x] Determinant
- [ ] Matrix inverse
- [ ] LU decomposition
- [ ] 3D software renderer
