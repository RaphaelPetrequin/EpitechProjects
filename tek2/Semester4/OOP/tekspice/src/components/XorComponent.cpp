/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** XorComponent.cpp
*/

#include "XorComponent.hpp"

namespace nts
{
    XorComponent::XorComponent(const std::string &name) : AComponent(name, CT_XOR, 3) {}

    Tristate XorComponent::compute(std::size_t tick, std::size_t pin)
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

        return (a ^ b);
    }
}