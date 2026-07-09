/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** Main.cpp
*/

#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <map>
#include "../include/Krell.hpp"

void help(void)
{
    std::ifstream file("assets/help.txt");
    std::string line;

    while (std::getline(file, line)) {
        std::cout << line << std::endl;
    }
}

Mode parseInput(char *argv[])
{
    std::string mode = argv[1];

    std::map<std::string, Mode> modeMap = {
        {"-h", HELP},
        {"-t", NCURSES},
        {"--text", NCURSES},
        {"-g", SFML},
        {"--graphical", SFML}
    };

    Mode currentMode = modeMap.count(mode) > 0 ? modeMap[mode] : ERROR;
    return currentMode;
}

int main(int argc, char *argv[])
{
    Mode mode = HELP;

    if (argc > 2) {
        std::cerr << "Invalid arguments. Try -h or --help for more informations" << std::endl;
        return EXIT_FAILURE;
    }

    if (argc == 1) {
        mode = NCURSES;
    } else {
        mode = parseInput(argv);
    }
    if (mode == ERROR) {
        std::cerr << "Invalid arguments. Try -h or --help for more informations" << std::endl;
        return EXIT_FAILURE;
    }
    if (mode == HELP) {
        help();
        return EXIT_SUCCESS;
    }

    Krell *k = Krell::getInstance(mode);
    k->displayMode();
    Krell::destroy();
    return EXIT_SUCCESS;
}
