/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4017Component.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class C4017Component : public AComponent
    {
        public:
            C4017Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;

        private:
            std::size_t counterState; // Keeps track of current active output (0-9)
    };
}