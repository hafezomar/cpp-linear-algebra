#pragma once
#include <iostream>
#include <limits>
#include <cstdlib>
#include <string_view>
#include <stdexcept>

inline void ignoreLine()
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

template <typename T>
T getNumber(T low, T high, std::string_view prompt)
{
    while (true)
    {
        std::cout << prompt;
        T num {};
        std::cin >> num;

        if (!std::cin)
        {
            if (std::cin.eof())
            {
                throw std::runtime_error("Input stream closed.");
            }

            std::cin.clear();
            ignoreLine();
            continue;
        }

        if (std::cin.peek() != '\n')
        {
            ignoreLine();
            continue;
        }

        ignoreLine();

        if (num >= low && num <= high)
        {
            return num;
        }
    }
}

inline void printMenuVec()
{
    std::cout << "==================\n";
    std::cout << "  Main Menu  \n";
    std::cout << "==================\n";
    std::cout << '\n';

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
}

inline void printMenuMatrix()
{
    std::cout << "==================\n";
    std::cout << "  Main Menu  \n";
    std::cout << "==================\n";
    std::cout << '\n';

    std::cout << "Choose an option below:\n";
    std::cout << "0. Exit\n";
    std::cout << "1. Add\n";
    std::cout << "2. Subtract\n";
    std::cout << "3. Transpose\n";
    std::cout << "4. Multiply\n";
    std::cout << "5. Determinant\n";
    std::cout << "6. Solve Ax = b system\n";
    std::cout << "7. Enter new matrices\n";
}