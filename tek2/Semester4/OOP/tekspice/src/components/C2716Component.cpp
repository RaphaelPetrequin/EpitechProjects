/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C2716Component.cpp
*/

#include "C2716Component.hpp"

namespace nts
{
    C2716Component::C2716Component(const std::string &name) : AComponent(name, CT_4001, 14) {}

    Tristate C2716Component::compute(std::size_t tick, std::size_t pin)
    {
        (void)pin;
        (void)tick;
        return UNDEFINED;
    }
}