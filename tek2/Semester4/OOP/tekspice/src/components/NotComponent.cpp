/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** NotComponent.cpp
*/

#include "NotComponent.hpp"

namespace nts
{
    NotComponent::NotComponent(const std::string &name) : AComponent(name, CT_NOT, 2) {}

    Tristate NotComponent::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        if (pin != 2)
        {
            return UNDEFINED;
        }

        computing();

        Tristate a = getState(tick, 1);

        computing();

        return (Tristate)!a;
    }
}