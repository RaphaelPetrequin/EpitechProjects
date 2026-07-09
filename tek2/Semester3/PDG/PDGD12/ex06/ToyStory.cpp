/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** ToyStory.cpp
*/

#include "ToyStory.hpp"

void ToyStory::tellMeAStory(
    const std::string &filename,
    Toy &toy1, bool (Toy::*func1)(const std::string &),
    Toy &toy2, bool (Toy::*func2)(const std::string &))
{
    std::ifstream file(filename);
    if (!file) {
        std::cout << "Bad Story" << std::endl;
        return;
    }

    std::cout << toy1.getAscii() << "\n";
    std::cout << toy2.getAscii() << "\n";

    std::string line;
    bool toggle = true;
    while (std::getline(file, line)) {
        Toy &currentToy = toggle ? toy1 : toy2;
        bool (Toy::*currentFunc)(const std::string &) = toggle ? func1 : func2;
        toggle = !toggle;

        if (line.rfind("picture:", 0) == 0) {
            std::string picFilename = line.substr(8);
            if (!currentToy.setAscii(picFilename)) {
                Toy::Error error = currentToy.getLastError();
                std::cout << error.where() << ": " << error.what() << std::endl;
                return;
            }
            std::cout << currentToy.getAscii() << "\n";
        } else {
            if (!(currentToy.*currentFunc)(line)) {
                Toy::Error error = currentToy.getLastError();
                std::cout << error.where() << ": " << error.what() << std::endl;
                return;
            }
        }
    }
}
