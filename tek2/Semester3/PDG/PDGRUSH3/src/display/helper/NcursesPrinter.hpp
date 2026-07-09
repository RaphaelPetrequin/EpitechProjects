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

class NcursesPrinter {
    public:
        static void printTitle(const std::string &titleName, bool selected, int cols, int pos, bool closed) {
            std::string title = titleName;
            int padding = 0;

            if (closed) {
                if (selected) {
                    title = "=> [" + title + "]";
                } else {
                    title = " > [" + title + "]";
                }
            } else {
                if (selected) {
                    title = " => [" + title + "] <= ";
                }
                padding = (cols - title.size()) / 2;

                mvprintw(pos, 0, "%s", std::string(padding, '=').c_str());
            }
            if (selected) {
                NcursesHelper::printColored(2, pos, padding, title);
            } else {
                NcursesHelper::printColored(1, pos, padding, title);
            }
            
            size_t printedSize = title.size() + padding;;
            if (printedSize < size_t(cols)) {
                padding ++;
            }
            if (!closed) {
                mvprintw(pos, printedSize, "%s", std::string(padding, '=').c_str());
            }
        }

        static void printDetailsTitle(const std::string &titleName, int cols) {
            std::string title = " DETAILS OF " + titleName + " ";
            int padding = 0;

            padding = (cols - title.size()) / 2;

            mvprintw(0, 0, "%s", std::string(padding, '=').c_str());
            NcursesHelper::printColored(2, 0, padding, title);
            
            size_t printedSize = title.size() + padding;;
            if (printedSize < size_t(cols)) {
                padding ++;
            }
            mvprintw(0, printedSize, "%s", std::string(padding, '=').c_str());
        }

        static void printDetailsExit(int cols, int pos) {
            std::string str = "To exit details press 'd' ";
            int padding = 0;

            NcursesHelper::printColored(3, pos + 1, 0, str);
            
            padding = (cols - int(str.size())) < 0 ? 0 : cols - str.size();
            mvprintw(pos + 1, str.size(), "%s", std::string(padding, '=').c_str());
        }
};