/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Fantasia.hpp
*/

#pragma once

#include <iostream>
#include "APizza.hpp"
#include "Type.hpp"

namespace Plazza
{
    class Fantasia : public APizza
    {
        public:
            Fantasia(float cookingTimeMultiplier, Type::PizzaType type, Type::PizzaSize size)
            {
                _type = type;
                _size = size;
                _cookingTime = 1000 / cookingTimeMultiplier;

                _receipe = {
                    Type::Dough,
                    Type::Tomato,
                    Type::Eggplant,
                    Type::GoatCheese,
                    Type::ChiefLove
                };
            }
    };
}
