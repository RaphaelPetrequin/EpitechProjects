/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** SteelBlade.hpp
*/

#pragma once

#include "IFruitMixer.hpp"

class SteelBlade : public IFruitMixer::IBlade
{
public:
    unsigned int operator()(const IFruit& fruit) const override
    {
        return fruit.getVitamins();
    }
};
