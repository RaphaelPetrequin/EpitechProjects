/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** OrComponent.cpp
*/

#include "OrComponent.hpp"

namespace nts
{
    OrComponent::OrComponent(const std::string &name) : AComponent(name, CT_OR, 3) {}

    Tristate OrComponent::compute(std::size_t tick, std::size_t pin)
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

        return a | b;
    }
}