/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** FruitMixer.hpp
*/

#pragma once

#include "IFruitMixer.hpp"
#include "FruitBox.hpp"

class FruitMixer : public IFruitMixer
{
    public:
        FruitMixer();
        ~FruitMixer() override;

        unsigned int mixFruits(FruitBox& box) const override;
        void setBlade(IBlade* blade) override;

    private:
        IBlade* _blade;
};
