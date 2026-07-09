/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** IPizza.hpp
*/

#pragma once

namespace Plazza
{
    class IPizza
    {
        public:
            IPizza() = default;
            virtual ~IPizza() = default;

            virtual bool Cook(std::vector<int> &fridge, int cookId, int kitchenId) = 0;
    };
}
