/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** Droid.hpp
*/

#pragma once

#include <iostream>
#include <string>
#include <algorithm>

class Droid
{
    private:
        std::string _id;    //serial number
        size_t _energy; //energy before needed changes
        const size_t _attack;
        const size_t _toughness;
        std::string *_status;

    public:
        Droid(std::string serial = "");
        Droid(Droid const &other);
        ~Droid();

        std::string getId() const;
        size_t getEnergy() const;
        size_t getAttack() const;
        size_t getToughness() const;
        std::string *getStatus() const;

        void setId(const std::string &id);
        void setEnergy(size_t energy);
        void setStatus(std::string *status);

        void speak(const std::string &message) const;
        void print() const;

        Droid& operator=(Droid const &other);
        bool operator==(const Droid &other) const;
        bool operator!=(const Droid &other) const;
        Droid& operator<<(size_t &energy);
};

std::ostream& operator<<(std::ostream& os, const Droid& droid);
