/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** DisplayFactory.cpp
*/

#include "DisplayFactory.hpp"

namespace display
{
    using DisplayCreator = std::function<std::shared_ptr<IDisplay>(int, int, const std::vector<uint8_t>&)>;

    std::shared_ptr<IDisplay> DisplayFactory::create(DisplayMode mode, int width, int height, std::vector<uint8_t> pixels)
    {
        std::unordered_map<DisplayMode, DisplayCreator> _displayCreators = {
            {DisplayMode::SFML, [](int width, int height, const std::vector<uint8_t> pixels) { return std::make_shared<Sfml>(width, height, pixels); }},
            {DisplayMode::SDL2, [](int width, int height, const std::vector<uint8_t> pixels) { return std::make_shared<Sdl2>(width, height, pixels); }},
        };

        auto it = _displayCreators.find(mode);
        if (it != _displayCreators.end())
        {
            return it->second(width, height, pixels);
        }
        else
        {
            throw std::invalid_argument("Unknown display mode: " + std::to_string(mode));
        }
    }
}
