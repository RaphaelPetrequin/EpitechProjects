/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Paladin.hpp
*/

#pragma once

#include "Knight.hpp"
#include "Priest.hpp"

class Paladin : virtual public Knight, virtual public Priest
{
    public:
        Paladin(const std::string &name, int power);

        ~Paladin();

        int attack() override;

        int special() override;

        void rest() override;

        void damage(int damage);
};
