/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** FruitBox.hpp
*/

#pragma once

#include "IFruit.hpp"
#include <vector>
#include <ostream>
#include <algorithm>

class FruitBox
{
    private:
        unsigned int _size;
        std::vector<IFruit*> _fruits;
    public:
        FruitBox(unsigned int size);

        ~FruitBox();

        unsigned int getSize() const;

        std::vector<IFruit*> getFruits() const;

        unsigned int nbFruits() const;

        bool pushFruit(IFruit* fruit);

        IFruit* popFruit();

        FruitBox(const FruitBox&) = delete;

        FruitBox& operator=(const FruitBox&) = delete;

};

std::ostream& operator<<(std::ostream& os, const FruitBox& box);
