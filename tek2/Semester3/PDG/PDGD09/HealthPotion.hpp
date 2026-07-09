/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** HealthPotion.hpp
*/

#pragma once

#include "IPotion.hpp"

class HealthPotion : public IPotion
{
    public:
        HealthPotion() = default;

        ~HealthPotion() override = default;

        void apply(ICharacter* character, int print) const override;
};
