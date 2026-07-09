/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** PoisonPotion.cpp
*/

#include "PoisonPotion.hpp"
#include "ICharacter.hpp"

void PoisonPotion::apply(ICharacter* character, int print) const
{
    if (print == 1)
        std::cout << character->getName() << " has been poisoned." << std::endl;
    int hp = character->getHp() - 50;
    character->setHp(hp);
}
