/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** ClockComponent.hpp
*/

#pragma once

#include "AComponent.hpp"

namespace nts
{
    class ClockComponent : public AComponent
    {
        private:
            Tristate _state;
            Tristate _queue;
            size_t _currentTick;
            bool _recentlyUpdated;

        public:
            ClockComponent(const std::string &name);

            Tristate compute(std::size_t tick, std::size_t pin) override;

            void setQueue(Tristate state);

            void setTristate(Tristate state);

            Tristate getTristate();
    };
}