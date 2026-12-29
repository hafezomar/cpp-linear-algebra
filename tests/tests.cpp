#include "../include/Vector3.h"
#include "../include/Matrix.h"
#include <cmath>
#include <iostream>
#include <cstdlib>

#define CHECK(cond) \
    if (!(cond)) { std::cout << "FAILED line " << __LINE__ << '\n'; std::exit(1); }

#define CHECK_THROWS(expr) \
    { bool threw{ false }; \
      try { expr; } catch (const std::exception&) { threw = true; } \
      CHECK(threw); }

bool close(double a, double b)
{
    return std::abs(a - b) < 1e-9;
}

int main()
{
    // Vector3 tests

    const Vector3 a{ 1, 2, 3 };
    const Vector3 b{ 4, 5, 6 };
    const Vector3 zero{ 0, 0, 0 };

    CHECK((a.add(b).isEqual({ 5, 7, 9 })));
    CHECK((a.subtract(b).isEqual({ -3, -3, -3 })));
    CHECK((a.scale(2).isEqual({ 2, 4, 6 })));
    CHECK((a.cross(b).isEqual({ -3, 6, -3 })));
    CHECK((Vector3{ 3, 4, 0 }.normalize().isEqual({ 0.6, 0.8, 0 })));

    const Vector3 x{ 1, 0, 0 };
    const Vector3 y{ 0, 1, 0 };
    CHECK(close(x.angle(y), 1.5707963267948966));
    CHECK(close((Vector3{ 2, 0, 0 }).angle(Vector3{ 3, 3, 0 }), 0.7853981633974483));

    CHECK(close(a.dot(b), 32.0));
    CHECK((close(Vector3{ 3, 4, 0 }.length(), 5.0)));

    CHECK_THROWS(zero.normalize());
    CHECK_THROWS(zero.angle(a));
    CHECK_THROWS(a.angle(zero));

    CHECK(!a.isEqual(b));
    CHECK(!x.isEqual(y));

    // Matrix tests

    Matrix c { 3, 3 };
    Matrix d { 3, 3 };
    Matrix twobytwo { 2, 2 };
    c.set(0, 0, 1);
    d.set(2, 2, 3);
    const Matrix sum { c.add(d) };
    CHECK(close(sum.get(0, 0), 1.0));
    CHECK(close(sum.get(2, 2), 3.0));
    CHECK(close(sum.get(1, 1), 0.0));

    CHECK(c.isEqual(c));
    CHECK(!c.isEqual(d));
    CHECK(!c.isEqual(twobytwo));

    CHECK_THROWS(c.add(twobytwo));
    CHECK_THROWS(c.get(3, 0));
    CHECK_THROWS(c.get(0, 3));

    const Matrix e { 2, 3, { 1, 2, 3,
                            4, 5, 6 } };
    const Matrix f { 3, 2, { 10, 11,
                            20, 21,
                            30, 31 } };
    const Matrix expected { 2, 2, { 140, 146,
                                    320, 335 } };
    CHECK(e.multiply(f).isEqual(expected));

    std::cout << "All tests passed\n";
}