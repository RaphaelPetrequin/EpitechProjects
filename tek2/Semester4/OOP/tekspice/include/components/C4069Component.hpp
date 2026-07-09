/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4069Component.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class C4069Component : public AComponent
    {
        public:
            C4069Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}