/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4094Component.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class C4094Component : public AComponent
    {
        public:
            C4094Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;

        private:
            std::array<Tristate, 8> shiftRegister;   // Stores incoming data
            std::array<Tristate, 8> latchedRegister; // Stores latched data
    };
}