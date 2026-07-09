/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** FalseComponent.cpp
*/

#include "FalseComponent.hpp"

namespace nts
{
    FalseComponent::FalseComponent(const std::string &name) : AComponent(name, CT_FALSE, 1) {}

    Tristate FalseComponent::compute(std::size_t tick, std::size_t pin)
    {
        (void)pin;
        (void)tick;
        return FALSE;
    }
}