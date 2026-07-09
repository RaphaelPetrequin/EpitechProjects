/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Matrix.hpp
*/

#pragma once

#include <array>
#include <stdexcept>
#include <cstddef>
#include <iostream>
#include "MathExceptions.hpp"

namespace math
{
    /**
     * @class Matrix
     * @brief A generic fixed-size matrix class for mathematical operations.
     * This template class represents a matrix of dimensions Rows x Cols, storing elements
     * of type T (defaulting to double). It supports common matrix operations such as
     * element access, addition, scalar multiplication, matrix multiplication, and transposition.
     * @tparam Rows Number of rows in the matrix.
     * @tparam Cols Number of columns in the matrix.
     * @tparam T Type of the matrix elements (default: double).
     */
    template<std::size_t Rows, std::size_t Cols, typename T = double>
    class Matrix
    {
        public:
            std::array<std::array<T, Cols>, Rows> data{}; ///< Double array reprensting row and columns.

            Matrix() = default;

            T& operator()(std::size_t row, std::size_t col);
            const T& operator()(std::size_t row, std::size_t col) const;

            void print() const;

            Matrix<Rows, Cols, T> operator+(const Matrix<Rows, Cols, T>& other) const;
            Matrix<Rows, Cols, T> operator*(T scalar) const;
            Matrix<Rows, Cols, T> operator*(const Matrix<Rows, Cols, T>& other) const;
            Matrix<Cols, Rows, T> transpose() const;
    };
}
