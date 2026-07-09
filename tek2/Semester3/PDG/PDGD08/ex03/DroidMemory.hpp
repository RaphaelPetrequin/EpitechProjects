/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** DroidMemory.hpp
*/

#pragma once

#include <string>
#include <iostream>
#include <cstdlib>

class DroidMemory
{
    private:
        size_t _fingerprint;  // The memory's fingerprint (ID)
        size_t _exp;          // Experience acquired

    public:
        DroidMemory(size_t fingerprint = rand(), size_t exp = 0);

        size_t getFingerprint() const;
        size_t getExp() const;
        void setFingerprint(size_t fingerprint);
        void setExp(size_t exp);
        size_t getNbDroids() const;

        bool operator==(const DroidMemory &other) const;
        bool operator!=(const DroidMemory &other) const;
        bool operator<(const DroidMemory &other) const;
        bool operator>(const DroidMemory &other) const;
        bool operator<=(const DroidMemory &other) const;
        bool operator>=(const DroidMemory &other) const;

        // Allow comparison with size_t (exp value)
        bool operator<(size_t exp) const;
        bool operator>(size_t exp) const;
        bool operator<=(size_t exp) const;
        bool operator>=(size_t exp) const;

        DroidMemory& operator<<(const DroidMemory &other);
        DroidMemory& operator>>(DroidMemory &other);
        DroidMemory& operator+=(const DroidMemory &other);
        DroidMemory& operator+=(size_t exp);
        DroidMemory operator+(const DroidMemory& other) const;
        DroidMemory operator+(size_t exp) const;
};

std::ostream& operator<<(std::ostream& os, const DroidMemory& memory);
