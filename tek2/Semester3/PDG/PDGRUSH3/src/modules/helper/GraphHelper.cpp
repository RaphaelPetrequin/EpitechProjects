/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** GraphHelper.cpp
*/

#include "GraphHelper.hpp"
#include <iostream>
#include <deque>
#include <array>
#include <string>
#include <iomanip>


std::string GraphHelper::getMultipleGraph(const std::array<std::deque<int>, 3>& histories, int max, int cols)
{
    std::string graph = "";
    
    int size = histories[0].size();
    size = std::min(size, cols / 3);

    for (int i = 0; i < 6; i++) {
        if (i == 0) {
            graph += "100% ";
        } else if (i == 2) {
            graph += "40%  ";
        } else if (i == 5) {
            graph += "0%   ";
        } else {
            graph += "     ";
        }
        for (int h = 0; h < int(histories.size()); ++h) {
            float threshold = max * (1 - i * 0.2f);
            for (int j = 0; j < size; j++) {
                if (histories[h][j] >= threshold) {
                    graph += "#";
                } else {
                    graph += " ";
                }
            }
            graph += std::string((cols / 3) - size, ' ');
        }
        graph += "\n";
    }
    return graph;
}

std::string GraphHelper::getGraph(std::deque<int> history, int max, int cols)
{
    std::string graph = "";
    int size = history.size();
    size = size > cols - 4 ? cols - 4 : size;
    int i = 0;
    int j = 0;

    for (i = 0; i < 10; i++) {
        if (i == 0) {
            graph += "100% ";
        } else if (i == 5) {
            graph += "50%  ";
        } else if (i == 9) {
            graph += "0%   ";
        } else {
            graph += "     ";
        }
        for (j = 0; j < size; j++) {
            if (history[j] >= max - i * 10) {
                graph += "#";
            } else {
                graph += " ";
            }
        }
        graph += "\n";
    }
    return graph;
}

std::string GraphHelper::getUsageGraph(int usage, int cols)
{
    int nb = (cols - 8) * usage / 100;

    std::string graph = "["
        + std::string(nb, '#')
        + std::string(cols - 8 - nb, ' ')
        + "]";
    graph += " " + std::to_string(usage) + "%\n";
    return graph;
}