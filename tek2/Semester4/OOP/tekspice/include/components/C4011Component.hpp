/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4011Component.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class C4011Component : public AComponent
    {
        public:
            C4011Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}