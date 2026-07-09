/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** Droid.hpp
*/

#pragma once

#include "DroidMemory.hpp"
#include <iostream>

class Droid
{
    private:
        std::string _id;    // serial number
        size_t _energy;          // energy level
        const size_t _attack;    // attack power
        const size_t _toughness;     // toughness
        DroidMemory *_battleData;
        std::string *_status;
        DroidMemory _memory;    // memory module

    public:
        Droid(std::string serial);
        Droid(Droid const &other);
        ~Droid();

        std::string getId() const;
        size_t getEnergy() const;
        size_t getAttack() const;
        size_t getToughness() const;
        std::string *getStatus() const;
        DroidMemory *getBattleData() const;

        void setBattleData(DroidMemory *memory);
        void setId(const std::string &serial);
        void setEnergy(size_t energy);
        void setStatus(std::string *status);

        void speak(const std::string &message) const;
        void display() const;

        Droid& operator=(const Droid &other);
        bool operator==(const Droid &other) const;
        bool operator!=(const Droid &other) const;
        Droid& operator<<(size_t &energy);
};

std::ostream& operator<<(std::ostream& os, const Droid& droid);
