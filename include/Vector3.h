#pragma once
#include <cmath>
#include <iostream>

class Vector3
{
private:
    double m_x {};
    double m_y {};
    double m_z {};

public:
    Vector3(double x = 0, double y = 0, double z = 0)
    : m_x { x }, m_y { y }, m_z { z }
    {
    }

    void print() const
    {
        std::cout << "V(" << m_x << ", " << m_y << ", " << m_z << ")\n";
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

    Vector3 cross(const Vector3& other) const
    {
        return { m_y * other.m_z - m_z * other.m_y, -(m_x * other.m_z - m_z * other.m_x), m_x * other.m_y - m_y * other.m_x };
    }

    double length() const
    {
        return std::sqrt(dot(*this));
    }
};