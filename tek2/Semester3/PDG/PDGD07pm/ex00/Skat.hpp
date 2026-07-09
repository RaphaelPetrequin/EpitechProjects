/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** Skat.hpp
*/

#pragma once

#include <string>
#include <iostream>

class Skat
{
    private:
        std::string _name;
        int _stimPaks;

    public:
        Skat(std::string const&, int);
        Skat(std::string const&);
        Skat(int);
        Skat();
        ~Skat();
        int &stimPaks();
        const std::string &name() const;
        void shareStimPaks(int, int&);
        void addStimPaks(unsigned int);
        void useStimPaks();
        void status() const;
};
