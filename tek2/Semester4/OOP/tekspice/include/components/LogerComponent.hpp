/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** LogerComposent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class LogerComponent : public AComponent
    {
        public:
            LogerComponent(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}
