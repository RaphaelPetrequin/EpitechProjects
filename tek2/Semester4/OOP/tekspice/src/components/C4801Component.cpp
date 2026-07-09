/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4801Component.cpp
*/

#include "C4801Component.hpp"

namespace nts
{
    C4801Component::C4801Component(const std::string &name) : AComponent(name, CT_4801, 24)
    {
        for (auto &row : memory)
        {
            row.fill(UNDEFINED);
        }
    }

    Tristate C4801Component::compute(std::size_t tick, std::size_t pin)
    {
        // Tristate enable = getState(tick, 18);
        // Tristate write = getState(tick, 21);
        // Tristate read = getState(tick, 20);

        // if (enable == TRUE)
        // {
        //     return UNDEFINED;
        // }

        // std::size_t address = ((getState(tick, 1) == TRUE) << 9) |
        //                       ((getState(tick, 2) == TRUE) << 8) |
        //                       ((getState(tick, 3) == TRUE) << 7) |
        //                       ((getState(tick, 4) == TRUE) << 6) |
        //                       ((getState(tick, 5) == TRUE) << 5) |
        //                       ((getState(tick, 6) == TRUE) << 4) |
        //                       ((getState(tick, 7) == TRUE) << 3) |
        //                       ((getState(tick, 8) == TRUE) << 2) |
        //                       ((getState(tick, 23) == TRUE) << 1) |
        //                       (getState(tick, 22) == TRUE);

        // if (write == FALSE)
        // {
        //     memory[address] = {
        //         getState(tick, 9), getState(tick, 10), getState(tick, 11), getState(tick, 13),
        //         getState(tick, 14), getState(tick, 15), getState(tick, 16), getState(tick, 17)
        //     };
        // }
        // else if (read == FALSE)
        // {
        //     static const std::array<size_t, 8> dataPins = {9, 10, 11, 13, 14, 15, 16, 17};

        //     for (std::size_t i = 0; i < dataPins.size(); i++)
        //     {
        //         if (pin == dataPins[i])
        //         {
        //             return memory[address][i];
        //         }
        //     }
        // }
        (void)pin;
        (void)tick;
        return UNDEFINED;
    }
}
