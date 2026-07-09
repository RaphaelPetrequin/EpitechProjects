/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** ClockComponent.cpp
*/

#include "ClockComponent.hpp"

namespace nts
{
    ClockComponent::ClockComponent(const std::string &name) : AComponent(name, CT_CLOCK, 1)
    {
        _state = UNDEFINED;
        _queue = UNDEFINED;
        _currentTick = -1;
        _recentlyUpdated = false;
    }

    void ClockComponent::setTristate(Tristate state)
    {
        _state = state;
    }

    void ClockComponent::setQueue(Tristate state)
    {
        _queue = state;
        _recentlyUpdated = true;
    }

    Tristate ClockComponent::getTristate()
    {
        return _state;
    }

    Tristate ClockComponent::compute(std::size_t tick, std::size_t pin)
    {
        (void)pin;

        if (_currentTick == tick)
        {
            return _state;
        }
        else
        {
            _currentTick = tick;
        }

        if (tick == 0)
        {
            return UNDEFINED;
        }

        if (_recentlyUpdated == true)
        {
            _recentlyUpdated = false;
            _state = _queue;
            return _state;
        }

        switch (_state)
        {
            case TRUE:
                _state = FALSE;
                break;
            case FALSE:
                _state = TRUE;
                break;
            default:
                _state = UNDEFINED;
        }

        return _state;
    }
}