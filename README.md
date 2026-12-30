# cpp-linear-algebra

A header-only linear algebra library in C++17, written from scratch
with no external math libraries. Work in progress.

## Features
- `Vector3`: add, subtract, scale, dot, cross, length, angle,
  normalize, tolerance-based comparison, operator overloads
- `Matrix`: construction (empty or from values), element access,
  add, multiply, transpose, row swapping, tolerance-based
  comparison, print, operator overloads
- `solve(b)`: Gaussian elimination with partial pivoting, row
  equilibration, and a scaled singularity check
- `determinant()`: elimination with row-swap sign tracking and
  row-scaling restoration
- `Renderer` (in progress): perspective projection of a `Vector3`
  from a camera at `(0, 0, -4)` into a `ProjectedPoint` holding
  floating-point `row`, `col`, and `depth`; grid drawing comes next
- Exceptions for invalid input (zero vectors, bad indices, size
  mismatches, singular or nearly singular matrices)
- Interactive vector calculator with input validation (demo CLI)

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
- Matrices are stored row by row in one contiguous
  `std::vector<double>`; `index(i, j)` checks bounds and throws
  `std::out_of_range`
- `solve()` and `determinant()` share one private `eliminate()`
  helper, so equilibration, pivoting, and elimination live in a
  single place
- Row equilibration divides each row of the working copy by its
  largest magnitude before elimination, so one huge row cannot
  inflate the pivot threshold; `solve()` scales the right-hand
  side by the same factors, and `determinant()` multiplies the
  row scalings back into the result
- Partial pivoting picks the largest-magnitude pivot in the
  current column to limit rounding error
- Two named tolerances: `equalityTolerance` (`1e-9`, relative
  with a `1.0` floor) for comparisons, and `pivotTolerance`
  (`10000 * std::numeric_limits<double>::epsilon()`) scaled by
  the equilibrated matrix's largest magnitude for singularity
  checks
- `operator==` and `isEqual()` mean "close within tolerance",
  not exact floating-point equality
- `length` uses `std::hypot` to avoid overflow; `angle` uses
  `std::atan2(cross.length(), dot)` for stability near 0 and
  180 degrees
- `Renderer::project()` is a `const` method returning a
  `ProjectedPoint` value struct; canvas dimensions and camera are
  members of `Renderer`, while depth is local to each projection
- `Renderer::depthTolerance` uses the same
  `10000 * std::numeric_limits<double>::epsilon()` constant as
  `Matrix::pivotTolerance`, scaled by the largest magnitude among
  the point's `z`-component and the camera's `z`; depth at or behind
  that near plane throws `std::invalid_argument`
- Header-only library in `include/`; the interactive CLI is a demo

## Roadmap
- [x] Transpose and multiplication
- [x] Gaussian elimination with partial pivoting
- [x] Determinant
- [x] Operator overloads
- [x] Scaled tolerances and row equilibration
- [ ] Matrix inverse
- [ ] LU decomposition
- [x] Perspective projection with scaled near-plane checks
- [ ] 40×20 character grid (`#` per projected point)
- [ ] Lines and wireframe triangles
- [ ] `.ppm` image output and z-buffer
- [ ] Lighting and SDL window

Note: the Roadmap is subject to changes and could be altered in the future.
