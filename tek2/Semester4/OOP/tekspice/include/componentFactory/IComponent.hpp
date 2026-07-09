/*
** EPITECH PROJECT, 2024
** Bs_NanoTekSpice
** File description:
** IComponent.hpp
*/

#pragma once

#include <unordered_map>
#include <memory>
#include "Tristate.hpp"
#include "ComponentType.hpp"

namespace nts
{
    class IComponent
    {
        public:
            virtual ~IComponent() {};

            virtual Tristate compute(std::size_t tick, std::size_t pin) = 0;

            virtual void setLink(std::size_t pin, IComponent& other, std::size_t otherPin) = 0;
            virtual std::string getName() = 0;
            virtual ComponentType getType() = 0;
    };
}