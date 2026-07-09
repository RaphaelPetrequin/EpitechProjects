/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Knight.hpp
*/

#pragma once

#include "Peasant.hpp"

class Knight : virtual public Peasant
{
    public:
        Knight(const std::string &name, int power);

        ~Knight();

        int attack() override;

        int special() override;

        void rest() override;

        void damage(int damage);
};
