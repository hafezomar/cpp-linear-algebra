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