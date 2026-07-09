/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** Phaser.hpp
*/

#pragma once

#include <string>
#include <vector>
#include "Sounds.hpp"

class Phaser {
    public:
        enum AmmoType { REGULAR, PLASMA, ROCKET };

        Phaser(int maxAmmo, AmmoType type);
        ~Phaser();

        void fire();
        void ejectClip();
        void changeType(AmmoType newType);
        void reload();
        void addAmmo(AmmoType type);
        int getCurrentAmmos() const;

    private:
        static const int Empty = 0;
        int maxAmmo;
        AmmoType defaultType;
        std::vector<AmmoType> magazine;
};
