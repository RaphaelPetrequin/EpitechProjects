/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** Phaser.cpp
*/

#include "Phaser.hpp"
#include <iostream>

Phaser::Phaser(int maxAmmo, AmmoType type)
    : maxAmmo(maxAmmo), defaultType(type), magazine(maxAmmo, type) {}

Phaser::~Phaser() {}

void Phaser::fire()
{
    if (magazine.empty())
    {
        std::cout << "Clip empty, please reload" << std::endl;
    }
    else
    {
        AmmoType ammo = magazine.front();
        magazine.erase(magazine.begin());

        if (ammo == REGULAR)
        {
            std::cout << Sounds::Regular << std::endl;
        }
        else if (ammo == PLASMA)
        {
            std::cout << Sounds::Plasma << std::endl;
        }
        else if (ammo == ROCKET)
        {
            std::cout << Sounds::Rocket << std::endl;
        }
    }
}

void Phaser::ejectClip()
{
    magazine.clear();
}

void Phaser::changeType(AmmoType newType)
{
    defaultType = newType;
    std::cout << "Switching ammo to type: " << (newType == REGULAR ? "regular" : newType == PLASMA ? "plasma" : "rocket") << std::endl;
}

void Phaser::reload()
{
    std::cout << "Reloading..." << std::endl;
    magazine = std::vector<AmmoType>(maxAmmo, defaultType);
}

void Phaser::addAmmo(AmmoType type)
{
    if (magazine.size() >= static_cast<std::size_t>(maxAmmo)) {
        std::cout << "Clip full" << std::endl;
    } else {
        magazine.push_back(type);
    }
}

int Phaser::getCurrentAmmos() const
{
    return static_cast<int>(magazine.size());
}
