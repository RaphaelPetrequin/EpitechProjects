/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** PizzaFactory.hpp
*/

#pragma once

#include <memory>
#include <vector>
#include <cstdint>
#include "IPizza.hpp"
#include "Type.hpp"

namespace Plazza
{
    class PizzaFactory
    {
        public:
            static std::unique_ptr<IPizza> createPizza(Type::PizzaType type, Type::PizzaSize size, float cookingTimeMultiplier);
            static std::unique_ptr<IPizza> fromEncoded(const uint16_t &encodedPizzas, float cookingTimeMultiplier);
            static uint16_t encode(Type::PizzaType type, Type::PizzaSize size);
            static std::pair<Type::PizzaType, Type::PizzaSize> decode(uint16_t encoded);
    };
}
