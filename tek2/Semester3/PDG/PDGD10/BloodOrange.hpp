/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** BloodOrange.hpp
*/

#pragma once

#include "Orange.hpp"

class BloodOrange : public Orange
{
    public:
        BloodOrange();

        IFruit* clone() const override { return new BloodOrange(*this); }
};
