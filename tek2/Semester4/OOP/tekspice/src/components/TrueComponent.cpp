/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** TrueComponent.cpp
*/

#include "TrueComponent.hpp"

namespace nts
{
    TrueComponent::TrueComponent(const std::string &name) : AComponent(name, CT_TRUE, 1) {}

    Tristate TrueComponent::compute(std::size_t tick, std::size_t pin)
    {
        (void)pin;
        (void)tick;
        return TRUE;
    }
}