/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C2716Component.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class C2716Component : public AComponent
    {
        public:
            C2716Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}