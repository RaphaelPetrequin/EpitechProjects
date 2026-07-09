/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** NotComponent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class NotComponent : public AComponent
    {
        public:
            NotComponent(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}