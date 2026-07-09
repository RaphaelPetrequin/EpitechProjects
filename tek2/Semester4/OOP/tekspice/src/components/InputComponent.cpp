/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** Input.cpp
*/

#include "InputComponent.hpp"

namespace nts
{
    InputComponent::InputComponent(const std::string &name) : AComponent(name, CT_INPUT, 1)
    {
        _value = UNDEFINED;
        _queue = UNDEFINED;
    }

    void InputComponent::setValue(Tristate newValue)
    {
        _value = newValue;
    }

    Tristate InputComponent::getValue() const
    {
        return _value;
    }

    void InputComponent::setQueue(Tristate newValue)
    {
        _queue = newValue;
    }

    Tristate InputComponent::getQueue() const
    {
        return _queue;
    }

    Tristate InputComponent::compute(std::size_t tick, std::size_t pin)
    {
        (void)pin;
        (void)tick;
        return _value;
    }
}
