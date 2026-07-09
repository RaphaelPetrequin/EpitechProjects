/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** Almond.hpp
*/

#pragma once

#include "ANut.hpp"

class Almond : public ANut
{
    public:
        Almond();

        IFruit* clone() const override { return new Almond(*this); }
};
