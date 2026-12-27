#include "../include/Vector3.h"
#include <iostream>

Vector3 getVector3()
{
    double x{}, y{}, z{};
    std::cout << "Enter x y z: ";
    std::cin >> x >> y >> z;
    return { x, y , z };
}

int operationMenu()
{
    constexpr int maxChoice{ 7 };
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
    std::cout << "7. Enter new vectors\n";
    do
    {
        std::cin >> choice;
        if (choice < 0 || choice > maxChoice)
            std::cout << "Invalid number, please try again.\n";
    } while (choice < 0 || choice > maxChoice);
    return choice;
}

void runOperation(int choice, const Vector3& a, const Vector3& b)
{
    switch(choice)
    {
        case 1:
        {
            a.add(b).print();
            break;
        }
        case 2:
        {
            a.subtract(b).print();
            break;
        }
        case 3:
        {
            std::cout << "Dot product: " << a.dot(b) << '\n';
            break;
        }
        case 4:
        {
            double k{};
            std::cout << "Enter the scaling factor: ";
            std::cin >> k;

            int which{};
            do
            {
                std::cout << "Choose the vector to scale (1 or 2): ";
                std::cin >> which;

                if (which != 1 && which != 2)
                {
                    std::cout << "Invalid number, please try again.\n";
                }
            } while (which != 1 && which != 2);

            const Vector3& target{ which == 1 ? a : b };
            target.scale(k).print();
            break;
        }
        case 5:
        {
            a.cross(b).print();
            break;
        }
        case 6:
        {
            int which{};
            do
            {
                std::cout << "Choose the vector for length (1 or 2): ";
                std::cin >> which;

                if (which != 1 && which != 2)
                {
                    std::cout << "Invalid number, please try again.\n";
                }
            } while (which != 1 && which != 2);

            const Vector3& target{ which == 1 ? a : b};
            std::cout << "Length: " << target.length() << '\n';
            break;
        }
    }
}

int main()
{  
    int choice{};
    std::cout << "First vector:\n";
    Vector3 v1 = getVector3();
    v1.print();

    std::cout << "Second vector:\n";
    Vector3 v2 = getVector3();
    v2.print();

    do 
    {
        choice = operationMenu();
        if (choice == 7)
        {
            v1 = getVector3();
            v2 = getVector3();
        }
        else if (choice != 0)
        {
            runOperation(choice, v1, v2);
        }
    } while (choice != 0);
}