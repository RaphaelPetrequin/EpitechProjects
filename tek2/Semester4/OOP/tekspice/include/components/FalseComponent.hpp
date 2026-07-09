/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** FalseComponent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class FalseComponent : public AComponent
    {
        public:
            FalseComponent(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}