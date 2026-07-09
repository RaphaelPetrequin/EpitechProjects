/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** ICharacter.hpp
*/

#pragma once

#include "IPotion.hpp"
#include "PoisonPotion.hpp"
#include "HealthPotion.hpp"
#include "PowerPotion.hpp"
#include <string>

class ICharacter
{
    public:
        virtual ~ICharacter() = default;

        virtual const std::string &getName() const = 0;

        virtual int getPower() const = 0;

        virtual int getHp() const = 0;

        virtual void setPower(int power) = 0;

        virtual void setHp(int health) = 0;

        virtual int attack() = 0;

        virtual int special() = 0;

        virtual void rest() = 0;

        virtual void damage(int damage) = 0;

        virtual void drink(const HealthPotion& potion) = 0;

        virtual void drink(const PowerPotion& potion) = 0;

        virtual void drink(const PoisonPotion& potion) = 0;

        virtual void drink(IPotion& potion) = 0;
};
