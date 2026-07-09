/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4001Component.cpp
*/

#include "C4001Component.hpp"

namespace nts
{
    C4001Component::C4001Component(const std::string &name) : AComponent(name, CT_4001, 14) {}

    Tristate C4001Component::compute(std::size_t tick, std::size_t pin)
    {
        Tristate a, b;

        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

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
                a = getState(tick, 12), b =getState(tick, 13);
                break;
            default:
                return UNDEFINED;
        }

        computing();

        return !(a | b);
    }
}
