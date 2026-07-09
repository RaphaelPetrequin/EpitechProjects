/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Buzz.cpp
*/

#include "Buzz.hpp"

Buzz::Buzz(const std::string &name, const std::string &filename)
    : Toy(BUZZ, name, filename.empty() ? "buzz.txt" : filename)
{}

bool Buzz::speak(const std::string &statement)
{
    std::cout << "BUZZ: " << getName() << " \"" << statement << "\"" << std::endl;
    return true;
}

// bool Toy::speak_es(const std::string &statement, Error &error)
// {
//     std::cout << "BUZZ: " << getName() << " senorita" << " \"" << statement << "\"" << " senorita" << std::endl;
//     return true;
// }
