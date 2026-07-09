/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** OutputComponent.cpp
*/

#include "OutputComponent.hpp"

namespace nts
{
    OutputComponent::OutputComponent(const std::string &name) : AComponent(name, CT_OUTPUT, 1)
    {
        _value = UNDEFINED;
    }

    void OutputComponent::setValue(Tristate newValue)
    {
        _value = newValue;
    }

    Tristate OutputComponent::compute(std::size_t tick, std::size_t pin)
    {
        setValue(getState(tick, pin));
        return _value;
    }

    Tristate OutputComponent::getValue() const
    {
        return _value;
    }
}