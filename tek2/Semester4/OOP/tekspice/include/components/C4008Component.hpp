/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4008Component.hpp
*/

#pragma once

#include "AComponent.hpp"
#include <array>

namespace nts
{
    class C4008Component : public AComponent
    {
    public:
        C4008Component(const std::string &name);
        Tristate compute(std::size_t tick, std::size_t pin) override;

    private:
        std::array<Tristate, 4> carryBuffer = {FALSE, FALSE, FALSE, FALSE}; // Stores intermediate carry values
    };
}