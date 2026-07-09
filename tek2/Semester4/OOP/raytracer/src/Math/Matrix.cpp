/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Matrix.cpp
*/

#include "Matrix.hpp"

namespace math
{
    /**
     * @brief Accesses a modifiable element of the matrix.
     * @tparam Rows Number of rows in the matrix.
     * @tparam Cols Number of columns in the matrix.
     * @tparam T Type of the matrix elements.
     * @param row Row index.
     * @param col Column index.
     * @return Reference to the element at the specified row and column.
     */
    template<std::size_t Rows, std::size_t Cols, typename T>
    T& Matrix<Rows, Cols, T>::operator()(std::size_t row, std::size_t col)
    {
        return data.at(row).at(col);
    }

    /**
     * @brief Accesses a read-only element of the matrix.
     * @tparam Rows Number of rows in the matrix.
     * @tparam Cols Number of columns in the matrix.
     * @tparam T Type of the matrix elements.
     * @param row Row index.
     * @param col Column index.
     * @return Const reference to the element at the specified row and column.
     */
    template<std::size_t Rows, std::size_t Cols, typename T>
    const T& Matrix<Rows, Cols, T>::operator()(std::size_t row, std::size_t col) const
    {
        return data.at(row).at(col);
    }

    /**
     * @brief Adds two matrices element-wise.
     * @tparam Rows Number of rows in the matrix.
     * @tparam Cols Number of columns in the matrix.
     * @tparam T Type of the matrix elements.
     * @param other Matrix to be added.
     * @return A new matrix containing the element-wise sum.
     */
    template<std::size_t Rows, std::size_t Cols, typename T>
    Matrix<Rows, Cols, T> Matrix<Rows, Cols, T>::operator+(const Matrix<Rows, Cols, T>& other) const
    {
        Matrix<Rows, Cols, T> result;

        for (std::size_t i = 0; i < Rows; ++i)
        {
            for (std::size_t j = 0; j < Cols; ++j)
            {
                result(i, j) = data[i][j] + other(i, j);
            }
        }

        return result;
    }

    /**
     * @brief Multiplies each element of the matrix by a scalar.
     * @tparam Rows Number of rows in the matrix.
     * @tparam Cols Number of columns in the matrix.
     * @tparam T Type of the matrix elements.
     * @param scalar Scalar value to multiply each matrix element by.
     * @return A new matrix containing the scaled elements.
     */
    template<std::size_t Rows, std::size_t Cols, typename T>
    Matrix<Rows, Cols, T> Matrix<Rows, Cols, T>::operator*(T scalar) const
    {
        Matrix<Rows, Cols, T> result;

        for (std::size_t i = 0; i < Rows; ++i)
        {
            for (std::size_t j = 0; j < Cols; ++j)
            {
                result(i, j) = data[i][j] * scalar;
            }
        }

        return result;
    }

    /**
     * @brief Performs element-wise multiplication of two matrices.
     * @tparam Rows Number of rows in the matrix.
     * @tparam Cols Number of columns in the matrix.
     * @tparam T Type of the matrix elements.
     * @param other Matrix to multiply element-wise.
     * @return A new matrix containing the element-wise products.
     * @throw std::invalid_argument If matrix dimensions do not match.
     */
    template<std::size_t Rows, std::size_t Cols, typename T>
    Matrix<Rows, Cols, T> Matrix<Rows, Cols, T>::operator*(const Matrix<Rows, Cols, T>& other) const
    {
        if (Rows != Cols)
        {
            throw MathException("Matrix multiplication requires matching dimensions.", HERE);
        }

        Matrix<Rows, Cols, T> result;

        for (std::size_t i = 0; i < Rows; ++i)
        {
            for (std::size_t j = 0; j < Cols; ++j)
            {
                result(i, j) = data[i][j] * other(i, j);
            }
        }

        return result;
    }

    /**
     * @brief Returns the transpose of the matrix.
     * @tparam Rows Number of rows in the matrix.
     * @tparam Cols Number of columns in the matrix.
     * @tparam T Type of the matrix elements.
     * @return A new matrix with rows and columns swapped.
     */
    template<std::size_t Rows, std::size_t Cols, typename T>
    Matrix<Cols, Rows, T> Matrix<Rows, Cols, T>::transpose() const
    {
        Matrix<Cols, Rows, T> result;

        for (std::size_t i = 0; i < Rows; ++i)
        {
            for (std::size_t j = 0; j < Cols; ++j)
            {
                result(j, i) = data[i][j];
            }
        }

        return result;
    }

    /**
     * @brief Prints the matrix in a human-readable format to standard output.
     * @tparam Rows Number of rows in the matrix.
     * @tparam Cols Number of columns in the matrix.
     * @tparam T Type of the matrix elements.
     */
    template<std::size_t Rows, std::size_t Cols, typename T>
    void Matrix<Rows, Cols, T>::print() const
    {
        for (std::size_t i = 0; i < Rows; ++i)
        {
            for (std::size_t j = 0; j < Cols; ++j)
            {
                std::cout << data[i][j] << " ";
            }

            std::cout << std::endl;
        }
    }
}
