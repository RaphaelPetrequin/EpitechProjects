/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** Input.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class InputComponent : public AComponent
    {
        private:
            Tristate _value;
            Tristate _queue;

        public:
            InputComponent(const std::string &name);

            void setValue(Tristate newValue);

            void setQueue(Tristate newValue);

            Tristate getValue() const;

            Tristate getQueue() const;

            Tristate compute(std::size_t tick, std::size_t pin) override;
    };
}
