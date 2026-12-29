#include "../include/Vector3.h"
#include "../include/Matrix.h"
#include <cassert>
#include <cmath>
#include <iostream>

bool close(double a, double b)
{
    return std::abs(a - b) < 1e-9;
}

int main()
{
    const Vector3 a{ 1, 2, 3 };
    const Vector3 b{ 4, 5, 6 };

    assert(a.add(b).isEqual({ 5, 7, 9 }));
    assert(a.subtract(b).isEqual({ -3, -3, -3 }));
    assert(a.scale(2).isEqual({ 2, 4, 6 }));
    assert(a.cross(b).isEqual({ -3, 6, -3 }));
    assert((Vector3{ 3, 4, 0 }.normalize().isEqual({ 0.6, 0.8, 0 })));

    const Vector3 x{ 1, 0, 0 };
    const Vector3 y{ 0, 1, 0 };
    assert(close(x.angle(y), 1.5707963267948966));
    assert(close(a.dot(b), 32.0));
    assert(close(Vector3{ 3, 4, 0 }.length(), 5.0));

    Matrix c { 3, 3 };
    Matrix d { 3, 3 };
    c.set(0, 0, 1);
    d.set(2, 2, 3);
    const Matrix sum { c.add(d) };
    assert(close(sum.get(0, 0), 1.0));
    assert(close(sum.get(2, 2), 3.0));
    assert(close(sum.get(1, 1), 0.0));

    std::cout << "All tests passed\n";
}