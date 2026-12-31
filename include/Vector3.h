#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <iostream>

class Vector3
{
private:
    static constexpr double equalityTolerance { 1e-9 };

    double m_x {};
    double m_y {};
    double m_z {};
    bool close(double a, double b) const
    {
        if (std::isnan(a) || std::isnan(b)) // redundant, but for clarity
        {
            return false;
        }

        if (a == b)
        {
            return true;
        }

        return std::abs(a - b) < equalityTolerance * std::max({ 1.0, std::abs(a), std::abs(b) }); // helper from tests
    }

public:
    Vector3(double x = 0, double y = 0, double z = 0)
    : m_x { x }, m_y { y }, m_z { z }
    {
    }

    void print() const
    {
        std::cout << "V(" << m_x << ", " << m_y << ", " << m_z << ")\n";
    }

    bool isEqual(const Vector3& o) const
    {
        return (close(m_x, o.m_x) && close(m_y, o.m_y) && close(m_z, o.m_z));
    }

    Vector3 add(const Vector3& other) const
    {
        return { m_x + other.m_x, m_y + other.m_y, m_z + other.m_z };
    }

    Vector3 subtract(const Vector3& other) const
    {
        return { m_x - other.m_x, m_y - other.m_y, m_z - other.m_z };
    }

    double dot(const Vector3& other) const
    {
        return m_x * other.m_x + m_y * other.m_y + m_z * other.m_z;
    }

    Vector3 scale(double k) const // k is a scale factor.
    {
        return { m_x * k, m_y * k, m_z * k };
    }

    // delegating overloads for operators
    Vector3 operator+(const Vector3& other) const { return add(other); }
    Vector3 operator-(const Vector3& other) const { return subtract(other); }
    Vector3 operator*(double s) const { return scale(s); }
    bool operator==(const Vector3& other) const { return isEqual(other); }
    bool operator!=(const Vector3& other) const { return !isEqual(other); }

    double x() const // helper for rendering
    {
        return m_x;
    }

    double y() const
    {
        return m_y; // helper for rendering
    }

    double z() const
    {
        return m_z; // helper for rendering
    }

    Vector3 cross(const Vector3& other) const
    {
        return { m_y * other.m_z - m_z * other.m_y, -(m_x * other.m_z - m_z * other.m_x), m_x * other.m_y - m_y * other.m_x };
    }

    double length() const
    {
        return std::hypot(m_x, m_y, m_z);
    }

    double angle(const Vector3& other) const
    {
        if (length() <= 0.0 || other.length() <= 0.0)
        {
            throw std::invalid_argument("Angle undefined for zero-vector.");
        }

        return std::atan2(cross(other).length(), dot(other));
    }

    Vector3 normalize() const
    {
        const double len = length(); 
        if (len <= 0)
        {
            throw std::invalid_argument("Cannot normalize zero-length vector.");
        }
        
        return scale(1.0/len);
    }
};

inline Vector3 operator*(double s, const Vector3& v)
{
    return v.scale(s);
}