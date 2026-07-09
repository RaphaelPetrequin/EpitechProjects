/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** Lemon.hpp
*/

#pragma once

#include "ACitrus.hpp"

class Lemon : public ACitrus
{
    public:
        Lemon();

        IFruit* clone() const override { return new Lemon(*this); }
};