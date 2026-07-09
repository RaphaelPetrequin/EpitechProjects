/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** GraphHelper.hpp
*/

#pragma once
#include <string>
#include <deque>
#include <array>

class GraphHelper
{
    public:
        static std::string getGraph(std::deque<int> history, int max, int cols);
        static std::string getMultipleGraph(const std::array<std::deque<int>, 3>& histories, int max, int cols);
        static std::string getUsageGraph(int usage, int cols);
};
