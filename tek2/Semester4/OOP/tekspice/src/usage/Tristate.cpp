/*
** EPITECH PROJECT, 2024
** Bs_NanoTekSpice
** File description:
** Tristate.cpp
*/

#include "Tristate.hpp"

namespace nts
{
    Tristate operator&(Tristate l, Tristate r)
    {
        if (l == FALSE || r == FALSE)
        {
            return FALSE;
        }

        if (l == UNDEFINED || r == UNDEFINED)
        {
            return UNDEFINED;
        }

        return TRUE;
    }

    Tristate operator|(Tristate l, Tristate r)
    {
        if (l == FALSE && r == FALSE)
        {
            return FALSE;
        }

        if (l == TRUE || r == TRUE)
        {
            return TRUE;
        }

        return UNDEFINED;
    }

    Tristate operator^(Tristate l, Tristate r)
    {
        if (l == UNDEFINED || r == UNDEFINED)
        {
            return UNDEFINED;
        }

        return static_cast<Tristate>(l != r);
    }

    Tristate operator!(Tristate t)
    {
        if (t == TRUE)
        {
            return FALSE;
        }

        if (t == FALSE)
        {
            return TRUE;
        }

        return UNDEFINED;
    }

    std::ostream &operator<<(std::ostream &s, Tristate v)
    {
        switch (v)
        {
            case TRUE:
                s << "1";
                break;
            case FALSE:
                s << "0";
                break;
            default:
                s << "U";
        }

        return s;
    }
}
