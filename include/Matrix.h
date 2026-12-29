#pragma once
#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>

class Matrix
{
private:
    std::size_t m_rows {};
    std::size_t m_cols {};
    std::vector<double> m_data {};
    std::size_t index(std::size_t i, std::size_t j) const
    {
        if (i >= m_rows || j >= m_cols)
        {
            throw std::out_of_range("Index out of range");
        }

        return i * m_cols + j;
    }

public:
    Matrix(std::size_t rows, std::size_t cols)
    : m_rows { rows }, m_cols { cols }, m_data(rows * cols, 0.0)
    {
    }

    Matrix(std::size_t rows, std::size_t cols,
       const std::vector<double>& values)
    : m_rows { rows }, m_cols { cols }, m_data { values } // second constructor for values.
{
    if (values.size() != rows * cols)
        throw std::invalid_argument("Wrong number of values.");
}

    bool isEqual(const Matrix& other) const
    {
        if (m_rows != other.m_rows || m_cols != other.m_cols) {
            return false;
        }

        for (std::size_t i { 0 }; i < m_rows; ++i)
        {
            for (std::size_t j { 0 }; j < m_cols; ++j)
            {
                const double a = get(i, j);
                const double b = other.get(i, j);

                if (std::isnan(a) || std::isnan(b)) {
                    return false;
                }

                if (a == b) {
                    continue;
                }

                if (std::abs(a - b) >= 1e-9) {
                    return false;
                }
            }
        }
        return true;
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
        std::cout << '\n';
    }

    Matrix add (const Matrix& other) const
    {
        if (m_rows != other.m_rows || m_cols != other.m_cols)
        {
            throw std::invalid_argument("Size mismatch: both matrices need to be of same size.");
        }

        std::size_t length { m_data.size() };
        Matrix addition {m_rows, m_cols};

        for (std::size_t i { 0 }; i < length; ++i)
        {
            addition.m_data[i] = m_data[i] + other.m_data[i];
        }
        return addition;
    }

    Matrix transpose() const
    {
        const std::size_t t_rows { m_cols };
        const std::size_t t_cols { m_rows }; // for readability
        Matrix transposed { t_rows, t_cols };
        for (std::size_t i { 0 }; i < t_rows; ++i)
        {
            for (std::size_t j { 0 }; j < t_cols; ++j)
            {
                transposed.set(i, j, get(j, i)); 
            }
        }
        return transposed;
    }

    Matrix multiply(const Matrix& other) const
    {
        if (m_cols != other.m_rows)
        {
            throw std::invalid_argument("Size mismatch: cannot multiply matrices of these sizes.");
        }

        Matrix multiplication { m_rows, other.m_cols};
        
        for (std::size_t i { 0 }; i < m_rows; ++i)
        {
            for (std::size_t j { 0 }; j < other.m_cols; ++j)
            {
                double sum { };
                for (std::size_t k { 0 }; k < m_cols; ++k)
                {
                    sum += get(i, k) * other.get(k, j);
                }
                multiplication.set(i, j, sum);
            }
        }
    return multiplication;
    }
};