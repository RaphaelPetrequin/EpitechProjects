/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** Skat.hpp
*/

#pragma once

#include "Phaser.hpp"
#include "KreogCom.hpp"
#include <string>
#include <iostream>

class Skat
{
    private:
        std::string _name;
        int _stimPaks;
        Phaser _phaser;
        KreogCom _kreogCom;

    public:
        // Skat(std::string const&, int);
        Skat(const std::string &name, int stimPaks, int serial, int x, int y, Phaser::AmmoType type);
        ~Skat();
        int &stimPaks();
        const std::string &name() const;
        void shareStimPaks(int, int&);
        void addStimPaks(unsigned int);
        void useStimPaks();
        void status() const;
        void fire();
        void locate() const;
        void reload();
        KreogCom &com();
};
