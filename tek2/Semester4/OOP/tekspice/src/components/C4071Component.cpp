/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4071Component.cpp
*/

#include "C4071Component.hpp"

namespace nts
{
    C4071Component::C4071Component(const std::string &name) : AComponent(name, CT_4071, 14) {}

    Tristate C4071Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        Tristate a, b;

        computing();

        switch (pin)
        {
            case 3:
                a = getState(tick, 1), b = getState(tick, 2);
                break;
            case 4:
                a = getState(tick, 5), b = getState(tick, 6);
                break;
            case 10:
                a = getState(tick, 8), b = getState(tick, 9);
                break;
            case 11:
                a = getState(tick, 12), b = getState(tick, 13);
                break;
            default:
                return UNDEFINED;
        }

        computing();

        return (Tristate)(a | b);
    }
}