#include "../include/Vector3.h"
#include <iostream>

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
    double x{}, y{}, z{};
    std::cout << "Enter x y z: ";
    std::cin >> x >> y >> z;
    return { x, y, z };
}

const Vector3& chooseVector(const Vector3& a, const Vector3& b)
{
    int which{};
    do
    {
        std::cout << "Choose a vector (1 or 2): ";
        std::cin >> which;

        if (which != 1 && which != 2)
        {
            std::cout << "Invalid number, please try again.\n";
        }
    } while (which != 1 && which != 2);

    return (which == 1) ? a : b;
}

MenuOption operationMenu()
{
    constexpr int maxChoice{ static_cast<int>(MenuOption::newVectors) };
    int choice{};
    std::cout << "==================\n";
    std::cout << "  Main Menu  \n";
    std::cout << "==================\n";
    std::cout << std::endl;

    std::cout << "Choose an option below:\n";
    std::cout << "0. Exit\n";
    std::cout << "1. Add\n";
    std::cout << "2. Subtract\n";
    std::cout << "3. Dot product\n";
    std::cout << "4. Scale\n";
    std::cout << "5. Cross product\n";
    std::cout << "6. Length of a vector\n";
    std::cout << "7. Angle\n";
    std::cout << "8. Normalize\n";
    std::cout << "9. Enter new vectors\n";
    do
    {
        std::cin >> choice;
        if (choice < 0 || choice > maxChoice)
            std::cout << "Invalid number, please try again.\n";
    } while (choice < 0 || choice > maxChoice);

    return static_cast<MenuOption>(choice);
}

void runOperation(MenuOption choice, const Vector3& a, const Vector3& b)
{
    switch (choice)
    {
        case MenuOption::add:
        {
            a.add(b).print();
            break;
        }
        case MenuOption::subtract:
        {
            a.subtract(b).print();
            break;
        }
        case MenuOption::dot:
        {
            std::cout << "Dot product: " << a.dot(b) << '\n';
            break;
        }
        case MenuOption::scale:
        {
            double k{};
            std::cout << "Enter the scaling factor: ";
            std::cin >> k;

            chooseVector(a, b).scale(k).print();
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
}