/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** IFruit.cpp
*/

#include "IFruit.hpp"
#include "iostream"

std::ostream& operator<<(std::ostream& os, const IFruit& fruit)
{
    os << "[name: " << "\"" << fruit.getName() << "\"" << ", vitamins: " << fruit.getVitamins()
    << ", peeled: " << (fruit.isPeeled() ? "true" : "false") << "]";
    return os;
}
