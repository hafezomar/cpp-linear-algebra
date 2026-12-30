#pragma once
#include "../include/Vector3.h"
#include <cstddef>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <limits>
#include <vector>

class Renderer
{
public:
    struct ProjectedPoint
    {
        double row { 0.0 };
        double col { 0.0 };
        double depth { 0.0 };
    };


private:
    static constexpr double depthTolerance { 10000.0 * std::numeric_limits<double>::epsilon() };
    std::size_t width {};
    std::size_t height {};
    Vector3 m_camera { 0, 0, -4 }; // this is the viewpoint; we start from (0, 0, -4)
    std::vector<char> m_cells {};

public:
    Renderer(std::size_t width, std::size_t height)
    : width { width }, height { height }
    {
        if (width == 0 || height == 0)
        {
            throw std::invalid_argument("Renderer width and height must be non-zero.");
        }
    }

    ProjectedPoint project(const Vector3& v) const
    {
        if (!(std::isfinite(v.x())) || !(std::isfinite(v.y())) || !(std::isfinite(v.z())))
        {
            throw std::invalid_argument("Vector components must be finite.");
        }

        double depth = v.z() - m_camera.z();
        double scale = std::max({std::abs(v.z()), std::abs(m_camera.z())}); // previously, I also used x and y in the scale test.
                                                                            // but it makes more sense to only include z since depth uses both z's.

        if (depth <= depthTolerance * scale)
        {
            throw std::invalid_argument("Point is at or behind the camera near plane.");
        }

        double row = height / 2 - height * (v.y() / depth);
        double col = width / 2 + width * (v.x() / depth);

        if (!(std::isfinite(row)) || !(std::isfinite(col)))
        {
            throw std::invalid_argument("Projected coordinates are not finite.");
        }

        return { row, col, depth };
    }
};