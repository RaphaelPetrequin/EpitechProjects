/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4017Component.cpp
*/

#include "C4017Component.hpp"

namespace nts
{
    C4017Component::C4017Component(const std::string &name) : AComponent(name, CT_4017, 16)
    {
        counterState = 0;
    }

    Tristate C4017Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        computing();

        Tristate clk = getState(tick, 14);
        Tristate reset = getState(tick, 15);
        Tristate enable = getState(tick, 13);

        computing();

        if (reset == TRUE)
        {
            counterState = 0;
        }
        else if (clk == TRUE && enable == FALSE)
        {
            counterState = (counterState + 1) % 10;
        }

        if (pin == 12)
        {
            return (counterState >= 5) ? TRUE : FALSE;
        }

        static const std::array<size_t, 10> outputPins = {3, 2, 4, 7, 10, 1, 5, 6, 9, 11};

        for (std::size_t i = 0; i < outputPins.size(); i++)
        {
            if (pin == outputPins[i])
            {
                return (counterState == i) ? TRUE : FALSE;
            }
        }

        return UNDEFINED;
    }
}