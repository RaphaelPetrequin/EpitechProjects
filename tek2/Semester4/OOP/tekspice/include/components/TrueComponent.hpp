/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** TrueComponent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class TrueComponent : public AComponent
    {
        public:
            TrueComponent(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}