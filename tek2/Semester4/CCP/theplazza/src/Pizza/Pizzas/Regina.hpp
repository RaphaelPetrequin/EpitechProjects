/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Regina.hpp
*/

#pragma once

#include <iostream>
#include "APizza.hpp"
#include "Type.hpp"

namespace Plazza
{
    class Regina : public APizza
    {
        public:
            Regina(float cookingTimeMultiplier, Type::PizzaType type, Type::PizzaSize size)
            {
                _type = type;
                _size = size;
                _cookingTime = 1000 / cookingTimeMultiplier;

                _receipe = {
                    Type::Dough,
                    Type::Tomato,
                    Type::Gruyere,
                    Type::Ham,
                    Type::Mushroom
                };
            }
    };
}
