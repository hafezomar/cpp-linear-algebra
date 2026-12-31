// tests.cpp - tests for Vector3 and Matrix

#include "../include/Vector3.h"
#include "../include/Matrix.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

#define CHECK(cond) \
    if (!(cond)) { std::cout << "FAILED line " << __LINE__ << '\n'; std::exit(1); }

#define CHECK_THROWS(expr) \
    { bool threw{ false }; \
      try { expr; } catch (const std::exception&) { threw = true; } \
      CHECK(threw); }

bool close(double a, double b)
{
    return std::abs(a - b) < 1e-9 * std::max({ 1.0, std::abs(a), std::abs(b) });
}

bool vecClose(const std::vector<double>& a, const std::vector<double>& b)
{
    if (a.size() != b.size())
    {
        return false;
    }

    for (std::size_t i { 0 }; i < a.size(); ++i)
    {
        if (!close(a[i], b[i]))
        {
            return false;
        }
    }
    return true;
}

bool satisfies(const Matrix& A, const std::vector<double>& b, const std::vector<double>& x)
{
    for (std::size_t i { 0 }; i < A.rows(); ++i)
    {
        double sum { 0.0 };
        for (std::size_t j { 0 }; j < A.cols(); ++j)
        {
            sum += A.get(i, j) * x[j];
        }
        if (!close(sum, b[i]))
        {
            return false;
        }
    }
    return true;
}

int main()
{

    // Vector3: arithmetic and basic properties
    const Vector3 a{ 1, 2, 3 };
    const Vector3 b{ 4, 5, 6 };
    const Vector3 zero{ 0, 0, 0 };

    CHECK((a.add(b).isEqual({ 5, 7, 9 })));
    CHECK((a.subtract(b).isEqual({ -3, -3, -3 })));
    CHECK((a.scale(2).isEqual({ 2, 4, 6 })));
    CHECK((a.cross(b).isEqual({ -3, 6, -3 })));
    CHECK(close(a.dot(b), 32.0));
    CHECK((close(Vector3{ 3, 4, 0 }.length(), 5.0)));
    CHECK((Vector3{ 3, 4, 0 }.normalize().isEqual({ 0.6, 0.8, 0 })));

    // Vector3: angles
    const Vector3 x{ 1, 0, 0 };
    const Vector3 y{ 0, 1, 0 };
    CHECK(close(x.angle(y), 1.5707963267948966));                                  // 90 degrees
    CHECK((close(Vector3{ 2, 0, 0 }.angle(Vector3{ 3, 3, 0 }), 0.7853981633974483))); // 45 degrees
    CHECK((close(Vector3{ 1, 1, 0 }.angle({ 1, 1.0000001, 0 }), 4.99999975e-8)));     // near-parallel
    CHECK((close(Vector3{ 1, 0, 0 }.angle({ -1, 0, 0 }), 3.1415926535897932)));       // antiparallel

    // Vector3: invalid input and equality
    CHECK_THROWS(zero.normalize());
    CHECK_THROWS(zero.angle(a));
    CHECK_THROWS(a.angle(zero));
    CHECK(!a.isEqual(b));
    CHECK(!x.isEqual(y));

    // Matrix: addition, subtraction and equality
    Matrix c { 3, 3 };
    Matrix d { 3, 3 };
    Matrix sizetest { 4, 5 };
    const Matrix twoByTwo { 2, 2 };
    c.set(0, 0, 1);
    d.set(2, 2, 3);
    const Matrix sum { c.add(d) };
    const Matrix subtract { c.subtract(d) };

    CHECK(close(subtract.get(0, 0), 1.0));
    CHECK(close(subtract.get(2, 2), -3.0));
    CHECK(close(subtract.get(1, 1), 0.0));
    CHECK_THROWS(c.subtract(sizetest));

    CHECK(close(sum.get(0, 0), 1.0));
    CHECK(close(sum.get(2, 2), 3.0));
    CHECK(close(sum.get(1, 1), 0.0));

    CHECK(c.isEqual(c));
    CHECK(!c.isEqual(d));
    CHECK(!c.isEqual(twoByTwo));

    // Matrix: transpose
    Matrix t { 2, 3 };
    t.set(0, 2, 3);
    CHECK(t.transpose().transpose().isEqual(t));
    CHECK(t.transpose().get(2, 0) == 3);

    // Matrix: multiplication
    const Matrix e { 2, 3, { 1, 2, 3,
                            4, 5, 6 } };
    const Matrix f { 3, 2, { 10, 11,
                            20, 21,
                            30, 31 } };
    const Matrix expected { 2, 2, { 140, 146,
                                    320, 335 } };
    CHECK(e.multiply(f).isEqual(expected));

    // Validation: size mismatches, bad indices, wrong value count
    CHECK_THROWS(c.add(twoByTwo));
    CHECK_THROWS(c.get(3, 0));
    CHECK_THROWS(c.get(0, 3));
    CHECK_THROWS(e.add(f));
    CHECK_THROWS(e.multiply(e));
    CHECK_THROWS((Matrix{ 2, 2, { 1, 2, 3 } }));
    CHECK_THROWS(c.set(3, 0, 1.0));
    CHECK_THROWS(c.set(0, 3, 1.0));

    // Vector3: algebraic identities
    CHECK(a.cross(b).isEqual(b.cross(a).scale(-1)));
    CHECK(a.cross(a).isEqual(zero));
    CHECK(close(a.dot(b), b.dot(a)));

    // Numerical edge cases
    CHECK((close(Vector3{ 1e200, 1e200, 0 }.length() / 1e200, 1.4142135623730951)));

    // Determinants

    const Matrix id3 { 3, 3, { 1, 0, 0,
                            0, 1, 0,
                            0, 0, 1 } };

    const Matrix twoByTwo2 { 2, 2, { 1, 2,
                                    3, 4 } };

    const Matrix swap2 { 2, 2, { 0, 1,
                                 1, 0 } };
    const Matrix system { 3, 3, { 2, 1, -1,
                                 -3, -1, 2,
                                 -2, 1, 2 } };
    const Matrix other { 3, 3, { 1, 0, 2,
                                 0, 3, 1,
                                 4, 0, 1 } };
    const Matrix singular { 2, 2, { 1, 2,
                                    2, 4 } };
    
    const Matrix dependent3 { 3, 3, { 1, 2, 3,
                                    2, 4, 6,
                                    7, 8, 9 } };
    
    CHECK(close(dependent3.determinant(), 0.0));
    CHECK_THROWS((dependent3.solve({ 1, 2, 3 })));
    CHECK(close(id3.determinant(), 1.0));
    CHECK(close(twoByTwo2.determinant(), -2.0));
    CHECK(close(swap2.determinant(), -1.0));
    CHECK(close(system.determinant(), -1.0));
    CHECK(close(other.determinant(), -21.0));
    CHECK(close(system.multiply(other).determinant(),
                system.determinant() * other.determinant()));
    CHECK(close(system.transpose().determinant(), system.determinant()));
    CHECK(close(singular.determinant(), 0.0));

    // Gaussian elimination
    const std::vector<double> rhs { 8, -11, -3 };
    const std::vector<double> z = system.solve(rhs);
    CHECK((vecClose(z, { 2.0, 3.0, -1.0 })));
    CHECK(satisfies(system, rhs, z));
    CHECK((vecClose(swap2.solve({ 3, 5 }), { 5.0, 3.0 })));
    CHECK(vecClose(id3.solve(rhs), rhs));
    CHECK_THROWS((singular.solve({ 1, 2 })));

    // Row equilibration and scaled tolerance
    // I'm aware that leaving trailing comments isn't very professional in practice,
    // but I'd like to say that learning about tolerances was a curse in disguise.
    // As much as I love the numerical precision of C++.. this was absolute hell! :D
    const Matrix scaledRow { 2, 2, { 1e20, 1e20,
                                     1,    2 } };
    CHECK((vecClose(scaledRow.solve({ 2e20, 3 }), { 1.0, 1.0 })));
    CHECK(close(scaledRow.determinant(), 1e20));

    const Matrix big { 1, 1, { 1e20 } };
    CHECK(big.isEqual(Matrix{ 1, 1, { std::nextafter(1e20, 1e21) } }));

    const Matrix empty { 0, 0 };
    CHECK(close(empty.determinant(), 1.0));
    const Matrix oneByOne { 1, 1, { 7 } };
    CHECK(close(oneByOne.determinant(), 7.0));
    CHECK((vecClose(oneByOne.solve({ 21 }), { 3.0 })));

    const Matrix zeroRow { 2, 2, { 0, 0,
                                   1, 2 } };
    CHECK(close(zeroRow.determinant(), 0.0));
    CHECK_THROWS((zeroRow.solve({ 1, 2 })));

    // swapRows
    Matrix toSwap { 2, 2, { 1, 2,
                            3, 4 } };
    toSwap.swapRows(0, 1);
    CHECK((toSwap.isEqual(Matrix{ 2, 2, { 3, 4,
                                           1, 2 } })));
    CHECK_THROWS(toSwap.swapRows(2, 0));

    // Operator overloads
    CHECK(c.add(d).isEqual(c + d));
    CHECK(c.subtract(d).isEqual(c - d));
    CHECK(e.multiply(f).isEqual(e * f));
    CHECK(c == c);
    CHECK(c != d);
    CHECK(a.add(b).isEqual(a + b));
    CHECK(a.scale(2).isEqual(a * 2.0));
    CHECK((Vector3{ 2, 0, 0 }.isEqual(2.0 * Vector3{ 1, 0, 0 })));

    std::cout << "All tests passed\n";
}