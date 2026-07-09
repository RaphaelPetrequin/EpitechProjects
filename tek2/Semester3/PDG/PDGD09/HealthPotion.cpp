/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** HealthPotion.cpp
*/

#include "HealthPotion.hpp"
#include "ICharacter.hpp"

void HealthPotion::apply(ICharacter* character, int print) const
{
    if (print == 1)
        std::cout << character->getName() << " feels rejuvenated." << std::endl;
    int hp = (character->getHp() + 50) > 100 ? 100 : (character->getHp() + 50);
    character->setHp(hp);
}
