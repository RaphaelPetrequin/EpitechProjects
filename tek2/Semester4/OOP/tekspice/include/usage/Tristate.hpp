/*
** EPITECH PROJECT, 2024
** Bs_NanoTekSpice
** File description:
** Tristate.hpp
*/

#pragma once

#include <iostream>

namespace nts
{
    enum Tristate
    {
        UNDEFINED = -1,
        FALSE = 0,
        TRUE = 1
    };

    Tristate operator&(Tristate l, Tristate r);
    Tristate operator|(Tristate l, Tristate r);
    Tristate operator^(Tristate l, Tristate r);
    Tristate operator!(Tristate t);
    std::ostream &operator<<(std::ostream &s, Tristate v);
}