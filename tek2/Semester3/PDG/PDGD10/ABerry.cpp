/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** ABerry.cpp
*/

#include "ABerry.hpp"

ABerry::ABerry(const std::string& name, unsigned int vitamins)
    : AFruit(name, vitamins)
{
    _peeled = true;
}
