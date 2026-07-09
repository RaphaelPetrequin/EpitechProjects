/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Priest.hpp
*/

#pragma once

#include "Enchanter.hpp"

class Priest : virtual public Enchanter
{
    public:
        Priest(const std::string &name, int power);

        ~Priest();

        int attack() override;

        int special() override;

        void rest() override;

        void damage(int damage);
};
