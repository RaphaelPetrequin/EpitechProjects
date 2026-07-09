/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** AFruit.hpp
*/

#pragma once

#include "IFruit.hpp"

class AFruit : public IFruit
{
    protected:
        std::string _name;
        unsigned int _vitamins;
        bool _peeled;

    public:
        AFruit(const std::string& name, unsigned int vitamins);

        virtual ~AFruit() = default;

        unsigned int getVitamins() const override;

        std::string getName() const override;

        bool isPeeled() const override;

        virtual void peel() override;
};
