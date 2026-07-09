/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** MyCat.cpp
*/

#include <iostream>
#include <fstream>
#include <string>

void processFile(const std::string& filename, bool& hasError)
{
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "MyCat: " << filename << ": No such file or directory" << std::endl;
        hasError = true;
        return;
    }
    std::string line;
    while (std::getline(file, line))
        std::cout << line << std::endl;
}

int main(int argc, char **argv)
{
    bool hasError = false;

    if (argc == 1) {
        std::string line;
        while (std::getline(std::cin, line))
            std::cout << line << std::endl;
    } else {
        for (int i = 1; i < argc; ++i)
            processFile(argv[i], hasError);
    }
    return hasError ? 84 : 0;
}
