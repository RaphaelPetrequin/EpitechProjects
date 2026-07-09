/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** C4801Component.hpp
*/

#pragma once

#include "AComponent.hpp"
#include <array>

namespace nts
{
    class C4801Component : public AComponent
    {
    public:
        C4801Component(const std::string &name);
        Tristate compute(std::size_t tick, std::size_t pin) override;

    private:
        std::array<std::array<Tristate, 8>, 1024> memory;
    };
}