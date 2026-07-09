/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** Grapefruit.hpp
*/

#pragma once

#include "ACitrus.hpp"

class Grapefruit : public ACitrus
{
    public:
        Grapefruit();

        IFruit* clone() const override { return new Grapefruit(*this); }
};
