/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** PowerPotion.hpp
*/

#pragma once

#include "IPotion.hpp"

class PowerPotion : public IPotion
{
    public:
        PowerPotion() = default;

        ~PowerPotion() override = default;

        void apply(ICharacter* character, int print) const override;
};
