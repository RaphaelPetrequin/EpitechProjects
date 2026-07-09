/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** OutputComponent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class OutputComponent : public AComponent
    {
        private:
            Tristate _value;

        public:
            OutputComponent(const std::string &name);

            void setValue(Tristate newValue);

            Tristate getValue() const;

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}