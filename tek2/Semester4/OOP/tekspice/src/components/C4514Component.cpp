/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4514Component.cpp
*/

#include "C4514Component.hpp"

namespace nts
{
    C4514Component::C4514Component(const std::string &name) : AComponent(name, CT_4514, 24)
    {
        outputs.fill(UNDEFINED);
    }

    Tristate C4514Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        computing();

        Tristate enable = getState(tick, 23);
        Tristate strobe = getState(tick, 1);
        Tristate selA = getState(tick, 2);
        Tristate selB = getState(tick, 3);
        Tristate selC = getState(tick, 21);
        Tristate selD = getState(tick, 22);

        computing();

        if (enable == TRUE || strobe == FALSE)
        {
            return UNDEFINED;
        }

        std::size_t selectedIndex = ((selD == TRUE) << 3) | ((selC == TRUE) << 2) | ((selB == TRUE) << 1) | (selA == TRUE);

        outputs[selectedIndex] = TRUE;

        static const std::array<size_t, 16> outputPins = {4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 16, 17, 18, 19, 20};

        for (std::size_t i = 0; i < outputPins.size(); i++)
        {
            if (pin == outputPins[i])
            {
                return outputs[i];
            }
        }

        return UNDEFINED;
    }
}
