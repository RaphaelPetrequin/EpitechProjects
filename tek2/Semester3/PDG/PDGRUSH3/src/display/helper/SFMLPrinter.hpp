/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** NcursersPrinter.hpp
*/

#pragma once
#include <ncurses.h>
#include <string>
#include <iostream>

#include "NcursesHelper.hpp"

class SFMLPrinter {
    public:
        static std::string printTitle(const std::string &titleName, bool selected, int cols, bool closed) {
            std::string title = " " + titleName + " ";
            std::string titleString = "";

            if (closed) {
                if (selected) {
                    title = "=> [" + title + "]";
                } else {
                    title = " > [" + title + "]";
                }
                return title + "\n";
            }
            if (selected) {
                title = " => [" + title + "] <= ";
            }
            int padding = (cols - title.size()) / 2;
            titleString = std::string(padding, '=') + title + std::string(padding, '=');

            return titleString;
        }
};