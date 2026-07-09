/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4030Component.hpp
*/

#pragma once

#include "AComponent.hpp"
#include "ComponentType.hpp"

namespace nts
{
    class C4030Component : public AComponent
    {
        public:
            C4030Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}