/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IDisplay.hpp
*/

#pragma once

#include <vector>
#include <iostream>
#include <cstdint>
#include <memory>
#include <functional>

namespace display
{
    class IDisplay
    {
        public:
            virtual ~IDisplay() = default;

            virtual bool isOpen() const = 0;
            virtual void update(const std::vector<uint8_t> &pixels) = 0;
            virtual void display() = 0;
            virtual void close() = 0;

            enum class RaytracerEvent
            {
                MOVE_X_POS,
                MOVE_X_NEG,
                MOVE_Y_POS,
                MOVE_Y_NEG,
                MOVE_Z_POS,
                MOVE_Z_NEG,
                ROTATE_X_POS,
                ROTATE_X_NEG,
                ROTATE_Y_POS,
                ROTATE_Y_NEG,
                ROTATE_Z_POS,
                ROTATE_Z_NEG
            };

            virtual std::vector<RaytracerEvent> processEvents() = 0;
        };
}