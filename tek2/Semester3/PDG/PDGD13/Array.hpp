/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** Array.hpp
*/

#pragma once
#include <iostream>
#include <stdexcept>
#include <functional>

template <typename Type, std::size_t Size>
class Array
{
    private:
        Type data[Size];

    public:
        Array()
        {
            for (std::size_t i = 0; i < Size; ++i) {
                data[i] = Type();
            }
        }

        Type& operator[](std::size_t index)
        {
            if (index >= Size)
                throw std::out_of_range("Out of range");
            return data[index];
        }

        const Type& operator[](std::size_t index) const
        {
            if (index >= Size)
                throw std::out_of_range("Out of range");
            return data[index];
        }

        std::size_t size() const
        {
            return Size;
        }

        void forEach(const std::function<void(const Type&)>& task) const
        {
            for (std::size_t i = 0; i < Size; ++i) {
                task(data[i]);
            }
        }

        template <typename U>
        Array<U, Size> convert(const std::function<U(const Type&)>& converter) const
        {
            Array<U, Size> result;
            for (std::size_t i = 0; i < Size; ++i) {
                result[i] = converter(data[i]);
            }
            return result;
        }

        Array<Type, Size>& operator=(const Array<Type, Size>& other)
        {
            for (std::size_t i = 0; i < Size; ++i) {
                data[i] = other.data[i];
            }
            return *this;
        }
};

template <typename Type, std::size_t Size>
std::ostream& operator<<(std::ostream& os, const Array<Type, Size>& arr)
{
    os << "[";
    for (std::size_t i = 0; i < arr.size(); ++i) {
        os << arr[i];
        if (i < arr.size() - 1)
            os << ", ";
    }
    os << "]";
    return os;
}
