/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** APizza.hpp
*/

#pragma once

#include <iostream>
#include <chrono>
#include <thread>

#include "IPizza.hpp"
#include "Logger.hpp"

namespace Plazza
{
    class APizza : public IPizza
    {
        protected:
            uint _cookingTime;
            std::vector<Type::Ingredients> _receipe;
            Type::PizzaType _type;
            Type::PizzaSize _size;

        public:
            APizza() = default;

            bool Cook(std::vector<int> &fridge, int cookId, int kitchenId) override
            {
                for (Type::Ingredients ingredient : _receipe)
                {
                    if (fridge[ingredient] == 0)
                    {
                        return false;
                    }
                }

                std::ostringstream logCooking;
                logCooking << "Kitchen " << kitchenId << " : " << "Cook " << cookId << " cooking " << Type::to_string(_type) << " " << Type::to_string(_size);
                Logger::Log(logCooking.str());

                for (Type::Ingredients ingredient : _receipe)
                {
                    fridge[ingredient]--;
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(_cookingTime));

                std::ostringstream logDone;
                logDone << "Kitchen " << kitchenId << " : " << "Cook " << cookId << " is done cooking " << Type::to_string(_type) << " " << Type::to_string(_size);
                Logger::Log(logDone.str());

                return true;
            }
    };
}
