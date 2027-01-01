#include "../include/Matrix.h"
#include "../include/InputValidation.h"
#include <iostream>
#include <string>
#include <vector>

enum class MenuOption
{
    exit = 0,
    add = 1,
    subtract = 2,
    transpose = 3,
    multiply = 4,
    determinant = 5,
    solve = 6,
    eigenvalue = 7,
    newMatrices = 8
};

const Matrix& chooseMatrix(const Matrix& a, const Matrix& b)
{
    const int which{ getNumber(1, 2, "Choose a matrix (1 or 2): ") };
    return (which == 1) ? a : b;
}

Matrix getMatrix()
{
    const std::size_t rows { getNumber<std::size_t>(1, 10, "Enter the number of rows (1-10): ") };
    const std::size_t cols { getNumber<std::size_t>(1, 10, "Enter the number of columns (1-10): ") };

    std::vector<double> data {};
    data.reserve(rows * cols);

    for (std::size_t i { 0 }; i < rows; ++i)
    {
        for (std::size_t j { 0 }; j < cols; ++j)
        {
            const double value { getNumber(-1e9, 1e9, "Enter the value for row " + std::to_string(i + 1) + ", column " + std::to_string(j + 1) + ": ") };
            data.push_back(value);
        }
    }
    return Matrix(rows, cols, data);
}

MenuOption operationMenu()
{
    constexpr int maxChoice { static_cast<int>(MenuOption::newMatrices) };
    constexpr int minChoice {};

    printMenuMatrix();

    int choice { getNumber(minChoice, maxChoice, "Enter a number between " + std::to_string(minChoice) + " and " + std::to_string(maxChoice) + ": ") };

    return static_cast<MenuOption>(choice);
}

void runOperation(MenuOption choice, const Matrix& a, const Matrix& b)
{
    try {
        switch(choice)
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
            case MenuOption::transpose:
            {
                const Matrix& transposeTarget { chooseMatrix(a, b) };
                transposeTarget.transpose().print();
                break;
            }
            case MenuOption::multiply:
            {
                (a * b).print();
                break;
            }
            case MenuOption::determinant:
            {
                const Matrix& determinantTarget { chooseMatrix(a, b) };
                std::cout << "Determinant: " << determinantTarget.determinant() << '\n';
                break;
            }
            case MenuOption::solve:
            {
                const Matrix& solveTarget { chooseMatrix(a, b) };
                std::vector<double> rhs {};
                for (std::size_t i { 0 }; i < solveTarget.rows(); ++i)
                {
                    const double value { getNumber(-1e9, 1e9, "Enter the value for row " + std::to_string(i + 1) + " of the right-hand side vector: ") };
                    rhs.push_back(value);
                }
                std::vector<double> solution { solveTarget.solve(rhs) };
                std::cout << "Solution vector:\n";
                for (std::size_t i { 0 }; i < solution.size(); ++i)
                {
                    std::cout << "x[" << i + 1 << "] = " << solution[i] << '\n';
                }
                break;
            }
            case MenuOption::eigenvalue:
            {
                const Matrix& eigenTarget { chooseMatrix(a, b) };
                std::vector<double> initialVector(eigenTarget.rows(), 1.0); // starting vector for power iteration
                auto [eigenvalue, eigenvector] = eigenTarget.powerIteration(initialVector);
                std::cout << "Dominant Eigenvalue: " << eigenvalue << '\n';
                std::cout << "Corresponding Eigenvector:\n";
                for (std::size_t i { 0 }; i < eigenvector.size(); ++i)
                {
                    std::cout << "v[" << i + 1 << "] = " << eigenvector[i] << '\n';
                }
                break;
            }
            case MenuOption::exit:
            case MenuOption::newMatrices:
            break; // main handles them
        }
    }
    catch (const std::exception& e)
    {
        std::cout << "ERROR: " << e.what() << '\n';
    }
}

int main()
{
    MenuOption choice {};

    std::cout << "First matrix:\n";
    Matrix m1 = getMatrix();
    m1.print();

    std::cout << "Second matrix:\n";
    Matrix m2 = getMatrix();
    m2.print();

    do
    {
        choice = operationMenu();
        if (choice == MenuOption::newMatrices)
        {
            std::cout << "First matrix:\n";
            m1 = getMatrix();
            std::cout << "Second matrix:\n";
            m2 = getMatrix();
        }
        else if (choice != MenuOption::exit)
        {
            runOperation(choice, m1, m2);
        }
    } while (choice != MenuOption::exit);

    return 0;
}