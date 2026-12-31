#include "../include/Vector3.h"
#include "../include/InputValidation.h"
#include <iostream>
#include <string>

constexpr double pi{ 3.14159265358979323846 };

enum class MenuOption
{
    exit = 0,
    add = 1,
    subtract = 2,
    dot = 3,
    scale = 4,
    cross = 5,
    length = 6,
    angle = 7,
    normalize = 8,
    newVectors = 9
};

Vector3 getVector3()
{
    double x { getNumber(-1e9, 1e9, "Enter the x-component: ") };
    double y { getNumber(-1e9, 1e9, "Enter the y-component: ") };
    double z { getNumber(-1e9, 1e9, "Enter the z-component: ") };

    return { x, y, z };
}

const Vector3& chooseVector(const Vector3& a, const Vector3& b)
{
    const int which{ getNumber(1, 2, "Choose a vector (1 or 2): ") };
    return (which == 1) ? a : b;
}

MenuOption operationMenu()
{
    constexpr int maxChoice{ static_cast<int>(MenuOption::newVectors) };
    constexpr int minChoice {};
    printMenuVec();

    int choice { getNumber(minChoice, maxChoice, "Enter a number between " + std::to_string(minChoice) + " and " + std::to_string(maxChoice) + ": ") };

    return static_cast<MenuOption>(choice);
}

void runOperation(MenuOption choice, const Vector3& a, const Vector3& b)
{
    switch (choice)
    {
        case MenuOption::add:
        {
            (a + b).print();
            break;
        }
        case MenuOption::subtract:
        {
            (a - b).print();
            break;
        }
        case MenuOption::dot:
        {
            std::cout << "Dot product: " << a.dot(b) << '\n';
            break;
        }
        case MenuOption::scale:
        {
            double k { getNumber(-1e9, 1e9, "Enter the scaling factor: ")};

            (chooseVector(a, b) * k).print();
            break;
        }
        case MenuOption::cross:
        {
            a.cross(b).print();
            break;
        }
        case MenuOption::length:
        {
            std::cout << "Length: " << chooseVector(a, b).length() << '\n';
            break;
        }
        case MenuOption::angle:
        {
            if (a.length() == 0.0 || b.length() == 0.0)
            {
                std::cout << "Angle is undefined for a zero vector.\n";
            }
            else
            {
                std::cout << "Angle: " << a.angle(b) << " rad\n";
                std::cout << "Converted to degrees: " << a.angle(b) * 180.0 / pi << "°\n";
            }
            break;
        }
        case MenuOption::normalize:
        {
            const Vector3& target{ chooseVector(a, b) };

            if (target.length() == 0.0)
                std::cout << "Cannot normalize a zero vector.\n";
            else
                target.normalize().print();
            break;
        }
        case MenuOption::newVectors:
        case MenuOption::exit: // main handles them
        break;
    }
}



int main()
{
    MenuOption choice{};
    std::cout << "First vector:\n";
    Vector3 v1 = getVector3();
    v1.print();

    std::cout << "Second vector:\n";
    Vector3 v2 = getVector3();
    v2.print();

    do
    {
        choice = operationMenu();
        if (choice == MenuOption::newVectors)
        {
            v1 = getVector3();
            v2 = getVector3();
        }
        else if (choice != MenuOption::exit)
        {
            runOperation(choice, v1, v2);
        }
    } while (choice != MenuOption::exit);

    return 0;
}