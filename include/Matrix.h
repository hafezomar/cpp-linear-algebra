#pragma once
#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <algorithm>
#include <limits>

class Matrix
{
private:
    static constexpr double equalityTolerance { 1e-9 }; // relative tolerance for comparisons
    static constexpr double pivotTolerance { 10000.0 * std::numeric_limits<double>::epsilon() }; // tolerances
    static constexpr double eigenTolerance { 1e-6 }; // tolerance for eigenvalue convergence

    std::size_t m_rows {};
    std::size_t m_cols {};
    std::vector<double> m_data {};
    std::size_t index(std::size_t i, std::size_t j) const
    {
        if (i >= m_rows || j >= m_cols)
        {
            throw std::out_of_range("Index out of range.");
        }

        return i * m_cols + j;
    }

    struct EliminationResult
    {
        std::vector<double> rhs;
        int swaps { 0 };
        double rowProduct { 1.0 }; // product of row scalings, restores det's original scale
        bool singular { false };
    };

    // shared elimination for solve() and determinant(). Mutates the working
    // copy a in place and returns the transformed rhs plus bookkeeping
    // pass {} for rhs when there is no right-hand side (determinant)
    EliminationResult eliminate(Matrix& a, const std::vector<double>& rhs) const
    {
        const std::size_t n { m_rows };
        EliminationResult result {};
        result.rhs = rhs;                       // empty for determinant
        const bool hasRhs { result.rhs.size() == n };

        // row equilibration; divide each row by its largest magnitude so one
        // huge row cannot inflate scale and falsely reject good pivots.
        for (std::size_t i { 0 }; i < n; ++i)
        {
            double rowMax { 0.0 };
            for (std::size_t j { 0 }; j < n; ++j)
            {
                rowMax = std::max(rowMax, std::abs(a.get(i, j)));
            }

            if (rowMax == 0.0)
            {
                result.singular = true;
                return result;
            }

            for (std::size_t j { 0 }; j < n; ++j)
            {
                a.set(i, j, a.get(i, j) / rowMax);
            }
            if (hasRhs)
            {
                result.rhs[i] /= rowMax;
            }
            result.rowProduct *= rowMax;
        }

        double scale { 0.0 }; // scale of the equilibrated matrix (~1.0)
        for (std::size_t i { 0 }; i < n; ++i)
        {
            for (std::size_t j { 0 }; j < n; ++j)
            {
                scale = std::max(scale, std::abs(a.get(i, j)));
            }
        }

        for (std::size_t k { 0 }; k < n; ++k)
        {
            std::size_t pivot_row { k };
            double best { std::abs(a.get(k, k)) };

            for (std::size_t i { k + 1 }; i < n; ++i)
            {
                const double candidate { std::abs(a.get(i, k)) };
                if (candidate > best)
                {
                    best = candidate;
                    pivot_row = i;
                }
            }

            if (best <= pivotTolerance * scale)
            {
                result.singular = true;
                return result;
            }

            if (pivot_row != k)
            {
                a.swapRows(k, pivot_row);
                if (hasRhs)
                {
                    std::swap(result.rhs[k], result.rhs[pivot_row]);
                }
                ++result.swaps;
            }

            for (std::size_t i { k + 1 }; i < n; ++i)
            {
                const double factor { a.get(i, k) / a.get(k, k) };
                a.set(i, k, 0.0);

                for (std::size_t j { k + 1 }; j < n; ++j)
                {
                    a.set(i, j, a.get(i, j) - factor * a.get(k, j));
                }
                if (hasRhs)
                {
                    result.rhs[i] -= factor * result.rhs[k];
                }
            }
        }

        return result;
    }

public:
    Matrix(std::size_t rows, std::size_t cols)
    : m_rows { rows }, m_cols { cols }, m_data(rows * cols, 0.0)
    {
    }

    Matrix(std::size_t rows, std::size_t cols,
       const std::vector<double>& values)
    : m_rows { rows }, m_cols { cols }, m_data { values } // second constructor for values
    {
    if (values.size() != rows * cols)
    {
        throw std::invalid_argument("Wrong number of values.");
    }
    }

    bool isEqual(const Matrix& other) const
    {
        if (m_rows != other.m_rows || m_cols != other.m_cols) 
        {
            return false;
        }

        for (std::size_t i { 0 }; i < m_rows; ++i)
        {
            for (std::size_t j { 0 }; j < m_cols; ++j)
            {
                const double a = get(i, j);
                const double b = other.get(i, j);

                if (std::isnan(a) || std::isnan(b)) 
                {
                    return false;
                }

                if (a == b) 
                {
                    continue;
                }

                if (std::abs(a - b) >=
                    equalityTolerance * std::max({ 1.0, std::abs(a), std::abs(b) }))
                {
                    return false;
                }
            }
        }
        return true;
    }

    std::size_t rows() const { return m_rows; } // helper for rows
    std::size_t cols() const { return m_cols; } // helper for cols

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
            for (std::size_t j { 0 }; j < m_cols; ++j ) 
            {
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

    void swapRows(std::size_t r1, std::size_t r2) // helper for gauss elim and dets (for now)
    {
        for (std::size_t j { 0 }; j < m_cols; ++j)
        {
            const double temp = get(r1, j);
            set(r1, j, get(r2, j));
            set(r2, j, temp);
        }
    }

    Matrix add(const Matrix& other) const
    {
        if (m_rows != other.m_rows || m_cols != other.m_cols)
        {
            throw std::invalid_argument("Size mismatch: both matrices need to be of same size.");
        }

        std::size_t length { m_data.size() };
        Matrix addition { m_rows, m_cols };

        for (std::size_t i { 0 }; i < length; ++i)
        {
            addition.m_data[i] = m_data[i] + other.m_data[i];
        }
        return addition;
    }

    Matrix subtract(const Matrix& other) const
    {
        if (m_rows != other.m_rows || m_cols != other.m_cols)
        {
            throw std::invalid_argument("Size mismatch: both matrices need to be of same size.");
        }

        std::size_t length { m_data.size() };
        Matrix subtraction { m_rows, m_cols };

        for (std::size_t i { 0 }; i < length; ++i)
        {
            subtraction.m_data[i] =  m_data[i] -  other.m_data[i];
        }
        return subtraction;
    }

    Matrix transpose() const
    {
        const std::size_t t_rows { m_cols }; // for readability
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

    // delegating overloads for operators
    Matrix operator+(const Matrix& other) const { return add(other); }
    Matrix operator-(const Matrix& other) const { return subtract(other); }
    Matrix operator*(const Matrix& other) const { return multiply(other); }
    bool operator==(const Matrix& other) const { return isEqual(other); }
    bool operator!=(const Matrix& other) const { return !isEqual(other); }

    std::vector<double> solve(const std::vector<double>& b) const
    {
        const std::size_t n { m_rows };
        if (m_cols != n || b.size() != n)
        {
            throw std::invalid_argument("Matrix must be square and match b size.");
        }

        Matrix a { *this };
        const EliminationResult result { eliminate(a, b) };
        if (result.singular)
        {
            throw std::runtime_error("Matrix is singular or nearly singular.");
        }

        std::vector<double> x(n, 0.0);

        for (std::size_t idx = n; idx-- > 0;)
        {
            double sum { result.rhs[idx] };
            for (std::size_t j { idx + 1 }; j < n; ++j)
            {
                sum -= a.get(idx, j) * x[j];
            }
            x[idx] = sum / a.get(idx, idx);
        }
        return x;
    }

    double determinant() const
    {
        if (m_cols != m_rows)
        {
            throw std::invalid_argument("Matrix must be square.");
        }

        Matrix a { *this };
        const EliminationResult result { eliminate(a, {}) };

        if (result.singular)
        {
            return 0.0;
        }

        const double sign { (result.swaps % 2 == 0) ? 1.0 : -1.0 };
        double det { sign * result.rowProduct };

        for (std::size_t i { 0 }; i < m_rows; ++i)
        {
            det *= a.get(i, i);
        }

        return det;
    }

    static std::vector<double> normalize(const std::vector<double>& v) // helper for power iteration
    {
        double length { 0.0 };
        for (double x : v)
        {
            length = std::hypot(length, x);
        }

        if (!std::isfinite(length) || length <= 0.0)
        {
            throw std::invalid_argument("Cannot normalize zero-length vector.");
        }

        std::vector<double> normalized(v.size());
        for (std::size_t i { 0 }; i < v.size(); ++i)
        {
            normalized[i] = v[i] / length;
        }
        return normalized;
    }

    static double dot(const std::vector<double>& a, const std::vector<double>& b) // helper for power iteration
    {
        if (a.size() != b.size())
        {
            throw std::invalid_argument("Vector dimension mismatch");
        }

        double result { 0.0 };

        for (std::size_t i { 0 }; i < a.size(); ++i)
        {
            result += a[i] * b[i];
        }

        return result;
    }

    std::vector<double> multiply(const std::vector<double>& v) const // helper for power iteration
    {
        if (v.size() != m_cols)
        {
            throw std::invalid_argument("Vector dimension mismatch");
        }

        std::vector<double> result(m_rows, 0.0);

        for (std::size_t i { 0 }; i < m_rows; ++i)
        {
            for (std::size_t j { 0 }; j < m_cols; ++j)
            {
                result[i] += get(i, j) * v[j];
            }
        }
        return result;
    }

  

    using EigenResult = std::pair<double, std::vector<double>>; // pair of eigenvalue and eigenvector

    // was quite fun learning about this algorithm, I never took eigenvalues in my linear algebra class, so thank you 3Blue1Brown
    EigenResult powerIteration(std::vector<double> v, std::size_t maxIterations = 1000) const
    {
        if (m_rows != m_cols)
        {
            throw std::invalid_argument("Matrix must be square.");
        }

        if (v.size() != m_rows)
        {
            throw std::invalid_argument("Initial vector size must match matrix dimension.");
        }

        double length = 0.0;
        for (double x : v)
        {
            length = std::hypot(length, x);
        }

        if (!(std::isfinite(length)) || length <= 0.0)
        {
            throw std::invalid_argument("Initial vector must be finite and non-zero.");
        }

        v = normalize(v);

        for (std::size_t i { 0 }; i < maxIterations; ++i)
        {
            // multiply matrix by vector
            std::vector<double> Av = multiply(v);

            // calculate eigenvalue
            double lambda = dot(v, Av);

            // check whether Av = lambda * v
            double error { 0.0 };

            for (std::size_t j { 0 }; j < v.size(); ++j)
            {
                error = std::hypot(error, Av[j] - lambda * v[j]);
            }

            if (error <= eigenTolerance * std::max(1.0, std::abs(lambda)))
            {
                return { lambda, v };
            }

            // normalize the new vector
            v = normalize(Av);
        }

        throw std::runtime_error("Power iteration did not converge.");
    }
};