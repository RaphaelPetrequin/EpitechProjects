/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** Coconut.hpp
*/

#pragma once

#include "ANut.hpp"

class Coconut : public ANut
{
public:
    Coconut();

    IFruit* clone() const override { return new Coconut(*this); }
};
