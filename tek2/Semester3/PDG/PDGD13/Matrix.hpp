/*
** EPITECH PROJECT, 2024
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** Matrix.hpp
*/

#pragma once

#include <iostream>
#include <vector>
#include <cmath>
#include <numbers>

template <unsigned int Rows, unsigned int Cols>
class Matrix
{
    private:
        std::vector<std::vector<double>> data;

    public:
        Matrix() : data(Rows, std::vector<double>(Cols, 0.0)) {}

        double operator()(unsigned int row, unsigned int col) const
        {
            return data[row][col];
        }

        double& operator()(unsigned int row, unsigned int col)
        {
            return data[row][col];
        }

        template <unsigned int OtherCols>
        Matrix<Rows, OtherCols> operator*(const Matrix<Cols, OtherCols>& other) const
        {
            Matrix<Rows, OtherCols> result;
            for (unsigned int i = 0; i < Rows; ++i)
            {
                for (unsigned int j = 0; j < OtherCols; ++j)
                {
                    for (unsigned int k = 0; k < Cols; ++k)
                    {
                        result(i, j) += this->operator()(i, k) * other(k, j);
                    }
                }
            }
            return result;
        }

        template <unsigned int OtherCols>
        Matrix<Rows, OtherCols>& operator*=(const Matrix<Cols, OtherCols>& other)
        {
            *this = (*this) * other;
            return *this;
        }

};

template <unsigned int Rows, unsigned int Cols>
std::ostream& operator<<(std::ostream& os, const Matrix<Rows, Cols>& mat)
{
    os << "[";
    for (unsigned int i = 0; i < Rows; ++i)
    {
        if (i > 0) os << ", ";
        os << "[";
        for (unsigned int j = 0; j < Cols; ++j)
        {
            os << mat(i, j);
            if (j < Cols - 1) os << ", ";
        }
        os << "]";
    }
    os << "]";
    return os;
}
