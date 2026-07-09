/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Special.hpp
*/

#pragma once

#include <iostream>
#include <vector>
#include "APizza.hpp"
#include "Type.hpp"

namespace Plazza
{
    class Special : public APizza
    {
        public:
            Special(float cookingTimeMultiplier, Type::PizzaType type, Type::PizzaSize size)
            {
                _type = type;
                _size = size;
                _cookingTime = 5000 / cookingTimeMultiplier;

                _receipe = {
                    Type::Dough,
                    Type::ChiefSauce,
                    Type::ChiefLove
                };
            }
    };
}
