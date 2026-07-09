/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** IPotion.hpp
*/

#pragma once

#include <iostream>

class ICharacter;

enum class PotionType
{
    Health,
    Power,
    Poison
};

class IPotion
{
    public:
        virtual ~IPotion() = default;

        virtual void apply(ICharacter* character, int print) const = 0;
};
