#include "../include/Renderer.h"
#include "../include/Vector3.h"
#include "../include/InputValidation.h"
#include <iostream>

Vector3 getVector3()
{
    double x { getNumber(-1e9, 1e9, "Enter the x-component: ") };
    double y { getNumber(-1e9, 1e9, "Enter the y-component: ") };
    double z { getNumber(-3.0, 1e9, "Enter the z-component: ") };
    return { x, y, z };
}

int askPoints()
{
    int x { getNumber(1, 100, "Enter the number of points you'd like to plot ( 1--> 100 ): ") };
    return x;
}

void plotPoints(int x)
{
    Renderer renderer { 40, 20 };
    renderer.clear();

    std::vector<Vector3> points {};

    for (std::size_t i { 0 }; i < x; ++i)
    {
        std::cout << "Point " << i + 1 << " out of " << x << '\n';
        points.push_back(getVector3());
        Renderer::ProjectedPoint p = renderer.project(points[i]);
        renderer.plot(p);
    }

    renderer.print();
}

int main()
{
    int nbIterations = askPoints();
    plotPoints(nbIterations);
    return 0;
}