/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** Raspberry.hpp
*/

#pragma once

#include "ABerry.hpp"

class Raspberry : public ABerry
{
    public:
        Raspberry();

        IFruit* clone() const override { return new Raspberry(*this); }
};
