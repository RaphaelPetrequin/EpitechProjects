/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4040Component.cpp
*/

#include "C4040Component.hpp"

namespace nts
{
    C4040Component::C4040Component(const std::string &name) : AComponent(name, CT_4040, 16)
    {
        _counterState = 0;
        _currentTick = -1;
        _lastState = UNDEFINED;
    }

    Tristate C4040Component::compute(std::size_t tick, std::size_t pin)
    {
        if (isComputing)
        {
            computing();
            return UNDEFINED;
        }

        computing();

        Tristate clk = getState(tick, 10);
        Tristate reset = getState(tick, 11);

        computing();

        if (reset == UNDEFINED || clk == UNDEFINED)
        {
            return UNDEFINED;
        }

        if (reset == TRUE)
        {
            _counterState = 0;
        }
        else if (clk == FALSE && _currentTick != tick && _lastState == TRUE)
        {
            _counterState = (_counterState + 1) % 4096;
            _currentTick = tick;
        }
        _lastState = clk;

        static const std::array<size_t, 12> outputPins = {9, 7, 6, 5, 3, 2, 4, 13, 12, 14, 15, 1};

        for (std::size_t i = 0; i < outputPins.size(); i++)
        {
            if (pin == outputPins[i])
            {
                return (_counterState & (1 << i)) ? TRUE : FALSE;
            }
        }

        return UNDEFINED;
    }
}
