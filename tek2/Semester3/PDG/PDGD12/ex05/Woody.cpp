/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Woody.cpp
*/

#include "Woody.hpp"

#include "Woody.hpp"

Woody::Woody(const std::string &name, const std::string &filename)
    : Toy(WOODY, name, filename.empty() ? "woody.txt" : filename)
{}

void Woody::speak(const std::string &statement)
{
    std::cout << "WOODY: " << getName() << " \"" << statement << "\"" << std::endl;
}

// bool Woody::speak_es(const std::string &statement)
// {
//     return false;
// }
