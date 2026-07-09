/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** IFruit.hpp
*/

#pragma once

#include <string>

class IFruit
{
    public:
        virtual ~IFruit() = default;

        virtual unsigned int getVitamins() const = 0;

        virtual std::string getName() const = 0;

        virtual bool isPeeled() const = 0;

        virtual void peel() = 0;

        virtual IFruit* clone() const = 0;
};

std::ostream& operator<<(std::ostream& os, const IFruit& fruit);
