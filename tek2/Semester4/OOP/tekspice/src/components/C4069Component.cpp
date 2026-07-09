/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4069Component.cpp
*/

#include "C4069Component.hpp"

namespace nts
{
    C4069Component::C4069Component(const std::string &name) : AComponent(name, CT_4069, 14) {}

    Tristate C4069Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        Tristate a;

        computing();

        switch (pin)
        {
            case 2:
                a = getState(tick, 1);
                break;
            case 4:
                a = getState(tick, 3);
                break;
            case 6:
                a = getState(tick, 5);
                break;
            case 8:
                a = getState(tick, 9);
                break;
            case 10:
                a = getState(tick, 11);
                break;
            case 12:
                a = getState(tick, 13);
                break;
            default:
                return UNDEFINED;
        }

        computing();

        return (Tristate)!a;
    }
}