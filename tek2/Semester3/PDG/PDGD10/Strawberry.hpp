/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** Strawberry.hpp
*/

#pragma once

#include "ABerry.hpp"

class Strawberry : public ABerry
{
    public:
        Strawberry();
        IFruit* clone() const override
        {
            return new Strawberry(*this);
        }
};
