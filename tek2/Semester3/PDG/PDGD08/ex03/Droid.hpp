/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** Droid.hpp
*/

#pragma once

#pragma once

#include "DroidMemory.hpp"
#include <iostream>

class Droid
{
    private:
        std::string _id;    //serial number
        size_t _energy; //energy before needed changes
        const size_t _attack;
        const size_t _toughness;
        std::string _status;
        DroidMemory _memory;

    public:
        Droid(std::string serial = "");
        Droid(const Droid &other);
        ~Droid();

        Droid& operator=(const Droid &other);
        bool operator==(const Droid &other) const;
        bool operator!=(const Droid &other) const;
        Droid& operator<<(size_t &energy);

        std::string getId() const;
        size_t getEnergy() const;
        size_t getAttack() const;
        size_t getToughness() const;
        std::string getStatus() const;
        const DroidMemory& getMemory() const;

        void setId(const std::string &id);
        void setEnergy(size_t energy);
        void setStatus(std::string *status);

        void speak(const std::string &message) const;
        void print() const;

        // Overloaded operator() for task assignment
        bool operator()(const std::string* task, size_t exp);
};

std::ostream& operator<<(std::ostream& os, const Droid& droid);
