/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4512Component.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class C4512Component : public AComponent
    {
        public:
            C4512Component(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}