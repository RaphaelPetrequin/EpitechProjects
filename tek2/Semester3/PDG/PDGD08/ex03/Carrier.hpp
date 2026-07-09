/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** Carrier.hpp
*/

#pragma once

#include <string>
#include <iostream>
#include "Droid.hpp"

class Carrier
{
    public:
        Carrier(const std::string& id);
        ~Carrier();

        size_t getEnergy() const;
        size_t getSpeed() const;
        const std::string& getId() const;

        Carrier& operator<<(Droid*& droid);
        Carrier& operator>>(Droid*& droid);
        Droid*& operator[](size_t index);
        const Droid* operator[](size_t index) const;
        Carrier& operator~();
        bool operator()(int x, int y);
        Carrier& operator<<(size_t& energy);

    private:
        std::string _id;
        size_t _energy;
        const size_t _attack;
        const size_t _toughness;
        size_t _speed;
        Droid* _droids[5];

        void recalculateSpeed();
};

std::ostream& operator<<(std::ostream& os, const Carrier& carrier);
