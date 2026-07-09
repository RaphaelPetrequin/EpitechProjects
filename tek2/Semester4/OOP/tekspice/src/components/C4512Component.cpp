/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4512Component.cpp
*/

#include "C4512Component.hpp"

namespace nts
{
    C4512Component::C4512Component(const std::string &name) : AComponent(name, CT_4512, 16) {}

    Tristate C4512Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        if (pin != 14)
        {
            return UNDEFINED;
        }

        computing();

        Tristate enable = getState(tick, 15);
        Tristate inhibit = getState(tick, 10);
        Tristate selA = getState(tick, 11);
        Tristate selB = getState(tick, 12);
        Tristate selC = getState(tick, 13);

        computing();

        if (enable == TRUE || enable == UNDEFINED || inhibit == UNDEFINED)
        {
            return UNDEFINED;
        }

        if (inhibit == TRUE)
        {
            return FALSE;
        }

        std::size_t selectedIndex = ((selC == TRUE) << 2) | ((selB == TRUE) << 1) | (selA == TRUE);

        static const std::array<int, 8> inputPins = {1, 2, 3, 4, 5, 6, 7, 9};

        if (selectedIndex >= inputPins.size())
        {
            return UNDEFINED;
        }

        return getState(tick, inputPins[selectedIndex]);
    }
}
