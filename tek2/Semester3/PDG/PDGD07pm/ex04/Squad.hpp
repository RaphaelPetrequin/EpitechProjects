/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** Squad.hpp
*/

#pragma once

#include "Skat.hpp"
#include <vector>

class Squad
{
    public:
        Squad(int posXBegin, int posYBegin, Phaser::AmmoType ammoType, int size = 5);
        ~Squad();

        void fire();
        void localisation() const;
        std::vector<Skat*> skats() const;
        Skat* at(int idx) const;
        int size() const;

        void foreach(std::vector<Skat*> skats, void (Skat::*actionPtr)());

    private:
        std::vector<Skat*> squad;
};

void foreach(std::vector<Skat*> skats, void (Skat::*actionPtr)());
