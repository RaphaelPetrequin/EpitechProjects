/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** AndComponent.cpp
*/

#include "AndComponent.hpp"

namespace nts
{
    AndComponent::AndComponent(const std::string &name) : AComponent(name, CT_AND, 3) {}

    Tristate AndComponent::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        if (pin != 3)
        {
            return UNDEFINED;
        }

        computing();

        Tristate a = getState(tick, 1), b = getState(tick, 2);

        computing();

        return a & b;
    }
}