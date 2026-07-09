/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** Algorithm.hpp
*/

#pragma once

template <typename T>
void swap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

template <typename T>
const T& min(const T& a, const T& b)
{
    return (b < a) ? b : a;
}

template <typename T>
const T& max(const T& a, const T& b)
{
    return (a < b) ? b : a;
}

template <typename T>
const T& clamp(const T& value, const T& minValue, const T& maxValue)
{
    if (value < minValue) return minValue;
    if (maxValue < value) return maxValue;
    return value;
}
