/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** NcursesHelper.hpp
*/

#pragma once
#include <ncurses.h>

class NcursesHelper {
    public:
        static void startColor() {
            start_color();
            use_default_colors();
            init_pair(1, -1, -1);
            init_pair(2, COLOR_GREEN, -1);
            init_pair(3, COLOR_RED, -1); 
        }

        static void setColor(int color) {
            attron(COLOR_PAIR(color));
        }

        static void resetColor(int color) {
            attroff(COLOR_PAIR(color));
        }

        static void printColored(int color, int y, int x, const std::string &str) {
            setColor(color);
            mvprintw(y, x, "%s", str.c_str());
            resetColor(color);
        }
};