/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Enchanter.hpp
*/

#pragma once

#include "Peasant.hpp"

class Enchanter : virtual public Peasant
{
    public:
        Enchanter(const std::string &name, int power);

        ~Enchanter();

        virtual int attack();

        virtual int special();

        virtual void rest();

        void damage(int damage);
};
