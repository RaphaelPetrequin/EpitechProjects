/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4008Component.cpp
*/

#include "C4008Component.hpp"

namespace nts
{
    C4008Component::C4008Component(const std::string &name) : AComponent(name, CT_4008, 14) {}

    Tristate C4008Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        Tristate a, b, carryIn;
        Tristate sum, carryOut = FALSE;

        computing();

        switch (pin)
        {
            case 10:
                a = getState(tick, 6), b = getState(tick, 7), carryIn = getState(tick, 9);
                break;
            case 11:
                a = getState(tick, 4), b = getState(tick, 5), carryIn = carryBuffer[0];
                break;
            case 12:
                a = getState(tick, 2), b = getState(tick, 3), carryIn = carryBuffer[1];
                break;
            case 13:
                a = getState(tick, 1), b = getState(tick, 15), carryIn = carryBuffer[2];
                break;
            case 14:
                return carryBuffer[3];
            default:
                return UNDEFINED;
        }

        computing();

        if (a == UNDEFINED || b == UNDEFINED || carryIn == UNDEFINED)
        {
            return UNDEFINED;
        }

        sum = (Tristate)((a ^ b) ^ carryIn);
        carryOut = (Tristate)((a && b) || (a && carryIn) || (b && carryIn));

        if (pin >= 10 && pin <= 13)
        {
            carryBuffer[pin - 10] = carryOut;
        }

        return sum;
    }
}
