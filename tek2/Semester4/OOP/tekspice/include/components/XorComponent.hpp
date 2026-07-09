/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** XorComponent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class XorComponent : public AComponent
    {
        public:
            XorComponent(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}