/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** PowerPotion.cpp
*/

#include "PowerPotion.hpp"
#include "ICharacter.hpp"

void PowerPotion::apply(ICharacter* character, int print) const
{
    if (print == 1)
        std::cout << character->getName() << "'s power is restored." << std::endl;
    int pow = (character->getPower() + 50) > 100 ? 100 : (character->getPower() + 50);
    character->setPower(character->getPower() + 50);
}
