/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** Squad.cpp
*/

#include "Squad.hpp"
#include "Sounds.hpp"
#include <iostream>

Squad::Squad(int posXBegin, int posYBegin, Phaser::AmmoType ammoType, int size)
{
    for (int i = 0; i < size; ++i) {
        int x = posXBegin + (i * 10);
        int y = posYBegin + (i * 15);
        Skat *skat = new Skat("Skat " + std::to_string(i), 5, i, x, y, ammoType);

        squad.push_back(skat);
        if (i > 0)
        {
            squad[i - 1]->com().addCom(i, x, y);
        }

        std::cout << "KreogCom " << i << " initialised" << std::endl;
    }
    if (size > 0) {
        squad.back()->com().removeCom();
    }
}

Squad::~Squad()
{
    for (auto skat : squad) {
        delete skat;
    }
}

void Squad::fire()
{
    for (auto skat : squad) {
        skat->fire();
    }
}

void Squad::localisation() const
{
    for (auto skat : squad) {
        skat->locate();
    }
}

std::vector<Skat*> Squad::skats() const
{
    return squad;
}

Skat *Squad::at(int idx) const
{
    if (idx < 0 || idx >= (int)squad.size()) {
        return nullptr;
    }
    return squad[idx];
}

int Squad::size() const
{
    return squad.size();
}

void Squad::foreach(std::vector<Skat*> skats, void (Skat::*actionPtr)())
{
    for (size_t i = 0; i < skats.size(); ++i) {
        (skats[i]->*actionPtr)();
    }
}

void foreach(std::vector<Skat*> skats, void (Skat::*actionPtr)())
{
    for (size_t i = 0; i < skats.size(); ++i) {
        (skats[i]->*actionPtr)();
    }
}