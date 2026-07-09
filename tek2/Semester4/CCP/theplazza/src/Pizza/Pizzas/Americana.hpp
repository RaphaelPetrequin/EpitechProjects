/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Americana.hpp
*/

#pragma once

#include <iostream>
#include "APizza.hpp"
#include "Type.hpp"

namespace Plazza
{
    class Americana : public APizza
    {
        public:
            Americana(float cookingTimeMultiplier, Type::PizzaType type, Type::PizzaSize size)
            {
                _type = type;
                _size = size;
                _cookingTime = 1000 / cookingTimeMultiplier;

                _receipe = {
                    Type::Dough,
                    Type::Tomato,
                    Type::Gruyere,
                    Type::Steak
                };
            }
    };
}
