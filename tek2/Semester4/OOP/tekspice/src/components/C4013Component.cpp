/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4013Component.cpp
*/

#include "C4013Component.hpp"

namespace nts
{
    C4013Component::C4013Component(const std::string &name) : AComponent(name, CT_4013, 14)
    {
        flipFlopState.fill(FALSE);
    }

    Tristate C4013Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        std::size_t index = (pin > 6) ? 1 : 0;
        std::size_t clkPin = (index == 0) ? 3 : 11;
        std::size_t dPin = (index == 0) ? 5 : 9;
        std::size_t setPin = (index == 0) ? 6 : 8;
        std::size_t resetPin = (index == 0) ? 4 : 10;

        computing();

        Tristate clk = getState(tick, clkPin);
        Tristate d = getState(tick, dPin);
        Tristate set = getState(tick, setPin);
        Tristate reset = getState(tick, resetPin);

        computing();

        if (set == TRUE)
        {
            flipFlopState[index] = TRUE;
        }
        else if (reset == TRUE)
        {
            flipFlopState[index] = FALSE;
        }
        else if (clk == TRUE)
        {
            flipFlopState[index] = d;
        }

        if (set == TRUE && reset == TRUE)
        {
            return flipFlopState[index];
        }

        if (pin == ((index == 0) ? 1 : 13))
        {
            return flipFlopState[index];
        }
        else if (pin == ((index == 0) ? 2 : 12))
        {
            return (flipFlopState[index] == TRUE) ? FALSE : TRUE;
        }

        return UNDEFINED;
    }
}
