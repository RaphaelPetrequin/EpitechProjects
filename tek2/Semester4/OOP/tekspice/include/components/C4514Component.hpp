/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4514Component.hpp
*/

#pragma once

#include "AComponent.hpp"
#include <array>

namespace nts
{
    class C4514Component : public AComponent
    {
        public:
            C4514Component(const std::string &name);
            Tristate compute(std::size_t tick, std::size_t pin) override;

        private:
            std::array<Tristate, 16> outputs;
    };
}