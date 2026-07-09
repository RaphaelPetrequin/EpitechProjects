/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4013Component.hpp
*/

#pragma once

#include "AComponent.hpp"
#include "Tristate.hpp"

namespace nts
{
    class C4013Component : public AComponent
    {
        public:
            C4013Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;

        private:
            std::array<Tristate, 2> flipFlopState = {FALSE, FALSE}; // Stores Q state for both flip-flops
    };
}