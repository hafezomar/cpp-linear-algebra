#pragma once
#include "../include/Vector3.h"
#include <iostream>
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
    void plotCell(long row, long col) // tiny helper
    {
        if (row < 0 || col < 0 || row >= static_cast<long>(height) || col >= static_cast<long>(width))
        {
            return;
        }

        std::size_t tRow = static_cast<std::size_t>(row);
        std::size_t tCol = static_cast<std::size_t>(col);

        m_cells[tRow * width + tCol] = '#';
    }

public:
    Renderer(std::size_t width, std::size_t height)
    : width { width }, height { height }, m_cells (width * height, ' ')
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

    void plot(const ProjectedPoint& p)
    {
        long rrow = std::lround(p.row);
        long rcol = std::lround(p.col);
        plotCell(rrow, rcol);
    }
    
    void clear()
    {
        m_cells.assign(width * height, ' ');
    }

    void print() const
    {
        for (std::size_t row { 0 }; row < height; ++row)
        {
            for (std::size_t col { 0 }; col < width; ++col)
            {
                std::cout << m_cells[row * width + col];
            }
            std::cout << '\n';
        }
        std::cout << '\n';
    }

    void bresenham(long x0, long y0, long x1, long y1)
    {
        long dx = std::abs(x1 - x0);
        long dy = -std::abs(y1 - y0);

        long sx = (x0 < x1) ? 1 : -1;
        long sy = (y0 < y1) ? 1 : -1;

        long err = dx + dy;

        while (true)
        {
            plotCell(y0, x0); // row, col

            if (x0 == x1 && y0 == y1)
                break;

            long e2 = 2 * err;

            if (e2 >= dy)
            {
                err += dy;
                x0 += sx;
            }

            if (e2 <= dx)
            {
                err += dx;
                y0 += sy;
            }
        }
    }
};