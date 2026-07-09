/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Peasant.hpp
*/


#pragma once

#include "ICharacter.hpp"
#include "PoisonPotion.hpp"
#include "HealthPotion.hpp"
#include "PowerPotion.hpp"
#include <string>
#include <stdexcept>
#include <iostream>

class Peasant : public ICharacter
{
    protected:
        const std::string _name;
        int _power;
        int _health;
        static constexpr int _max_points = 100;
        static constexpr int _min_points = 0;

    public:
        Peasant(const std::string &name, int power);

        ~Peasant();

        const std::string &getName() const;

        int getPower() const;

        int getHp() const;

        virtual void setPower(int power);

        virtual void setHp(int health);

        virtual int attack();

        virtual int special();

        virtual void rest();

        void damage(int damage);

        void drink(const HealthPotion& potion);
        void drink(const PowerPotion& potion);
        void drink(const PoisonPotion& potion);
        void drink(IPotion& potion);
};
