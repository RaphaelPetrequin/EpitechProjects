/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** OrComposent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class OrComponent : public AComponent
    {
        public:
            OrComponent(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}