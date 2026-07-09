/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4040Component.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class C4040Component : public AComponent
    {
        public:
            C4040Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;

        private:
            std::size_t _counterState; // Stores the 12-bit counter value
            size_t _currentTick;
            Tristate _lastState;
    };
}