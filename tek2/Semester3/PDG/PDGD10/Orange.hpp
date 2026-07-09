/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** Orange.hpp
*/

#pragma once

#include "ACitrus.hpp"

class Orange : public ACitrus
{
    public:
        Orange(std::string name = "orange", int vitamine = 7);

        IFruit* clone() const override { return new Orange(*this); }
};
