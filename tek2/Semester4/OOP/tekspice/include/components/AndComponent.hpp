/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** AndComponent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class AndComponent : public AComponent
    {
        public:
            AndComponent(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}