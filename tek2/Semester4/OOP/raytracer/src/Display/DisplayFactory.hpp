/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DisplayFactory.hpp
*/

#pragma once

#include "Types.hpp"
#include "IDisplay.hpp"
#include "Sfml/Sfml.hpp"
#include "Sdl2/Sdl2.hpp"

#include <memory>
#include <vector>
#include <unordered_map>
#include <functional>

namespace display
{
    class DisplayFactory
    {
        public:
            static std::shared_ptr<IDisplay> create(DisplayMode mode, int width, int height, std::vector<uint8_t> pixels);
    };
}
