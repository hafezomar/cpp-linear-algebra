#include "../include/Renderer.h"
#include "../include/Vector3.h"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

struct Edge
{
    std::size_t a {};
    std::size_t b {};
};

int main()
{
    Renderer renderer { 40, 20 };
    renderer.clear();

    // 8 corners, numbered 0..7: near face (z = 1), then far face (z = 3)
    const std::vector<Vector3> corners
    {
        { -1,  1, 1 }, // 0 top-left near
        {  1,  1, 1 }, // 1 top-right near
        {  1, -1, 1 }, // 2 bottom-right near
        { -1, -1, 1 }, // 3 bottom-left near
        { -1,  1, 3 }, // 4 top-left far
        {  1,  1, 3 }, // 5 top-right far
        {  1, -1, 3 }, // 6 bottom-right far
        { -1, -1, 3 }  // 7 bottom-left far
    };

    std::vector<Renderer::ProjectedPoint> projected {};
    for (std::size_t i { 0 }; i < corners.size(); ++i)
    {
        projected.push_back(renderer.project(corners[i]));
    }

    const std::vector<Edge> edges
    {
        { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 0 }, // near face
        { 4, 5 }, { 5, 6 }, { 6, 7 }, { 7, 4 }, // far face
        { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 }  // connecting corners
    };

    for (std::size_t i { 0 }; i < edges.size(); ++i)
    {
        const Renderer::ProjectedPoint& from { projected[edges[i].a] };
        const Renderer::ProjectedPoint& to { projected[edges[i].b] };

        renderer.bresenham(
            std::lround(from.col), std::lround(from.row),
            std::lround(to.col),   std::lround(to.row));
    }

    renderer.print();
    return 0;
}