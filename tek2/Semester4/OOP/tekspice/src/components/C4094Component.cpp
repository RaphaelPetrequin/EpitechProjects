/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4094Component.cpp
*/

#include "C4094Component.hpp"

namespace nts
{
    C4094Component::C4094Component(const std::string &name) : AComponent(name, CT_4094, 16)
    {
        shiftRegister.fill(FALSE);
    }

    Tristate C4094Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        computing();

        Tristate clk = getState(tick, 3);
        Tristate data = getState(tick, 2);
        Tristate strobe = getState(tick, 1);
        Tristate oe = getState(tick, 15);

        computing();

        if (clk == TRUE)
        {
            for (std::size_t i = 7; i > 0; i--)
            {
                shiftRegister[i] = shiftRegister[i - 1];
            }
            shiftRegister[0] = data;
        }

        if (strobe == TRUE)
        {
            latchedRegister = shiftRegister;
        }

        static const std::array<size_t, 8> outputPins = {4, 5, 6, 7, 14, 13, 12, 11};

        for (std::size_t i = 0; i < outputPins.size(); i++)
        {
            if (pin == outputPins[i])
            {
                return (oe == FALSE) ? latchedRegister[i] : UNDEFINED;
            }
        }

        if (pin == 9)
        {
            return shiftRegister[7];
        }

        return UNDEFINED;
    }
}