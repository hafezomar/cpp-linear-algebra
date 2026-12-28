#pragma once
#include <cassert>
#include <iostream>
#include <vector>

class Matrix
{
private:
    std::size_t m_rows {};
    std::size_t m_cols {};
    std::vector<double> m_data {};
    std::size_t index(std::size_t i, std::size_t j) const
    {
        assert(i < m_rows && j < m_cols && "index out of range");
        return i * m_cols + j;
    }

public:
    Matrix(std::size_t rows, std::size_t cols)
    : m_rows { rows }, m_cols { cols }, m_data(rows * cols, 0.0)
    {
    }

    double get(std::size_t i, std::size_t j) const
    {
        return m_data[index(i, j)];
    }

    void set(std::size_t i, std::size_t j, double value)
    {
        m_data[index(i, j)] = value;
    }

    void print() const
    {
        for (std::size_t i { 0 }; i < m_rows; ++i)
        {
            for (std::size_t j { 0 }; j < m_cols; ++j ) {
                if (j > 0) 
                {
                    std::cout << ' ';
                }
                std::cout << m_data[index(i, j)];
            }
            std::cout << '\n';
        }
    }
};