/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Sfml.hpp
*/

#pragma once

#include "IDisplay.hpp"

#include <SFML/Graphics.hpp>
#include <unordered_map>

namespace display
{
    class Sfml : public IDisplay
    {
        private:
            const std::unordered_map<sf::Keyboard::Key, IDisplay::RaytracerEvent> _keyMap = {
                {sf::Keyboard::Up, IDisplay::RaytracerEvent::MOVE_Y_POS},
                {sf::Keyboard::Down, IDisplay::RaytracerEvent::MOVE_Y_NEG},
                {sf::Keyboard::Left, IDisplay::RaytracerEvent::MOVE_X_POS},
                {sf::Keyboard::Right, IDisplay::RaytracerEvent::MOVE_X_NEG},
                {sf::Keyboard::W, IDisplay::RaytracerEvent::MOVE_Z_POS},
                {sf::Keyboard::S, IDisplay::RaytracerEvent::MOVE_Z_NEG}
            };

            const std::unordered_map<sf::Keyboard::Key, IDisplay::RaytracerEvent> _rotateKeyMap = {
                {sf::Keyboard::Up, IDisplay::RaytracerEvent::ROTATE_Y_POS},
                {sf::Keyboard::Down, IDisplay::RaytracerEvent::ROTATE_Y_NEG},
                {sf::Keyboard::Left, IDisplay::RaytracerEvent::ROTATE_X_POS},
                {sf::Keyboard::Right, IDisplay::RaytracerEvent::ROTATE_X_NEG},
                {sf::Keyboard::W, IDisplay::RaytracerEvent::ROTATE_Z_POS},
                {sf::Keyboard::S, IDisplay::RaytracerEvent::ROTATE_Z_NEG}
            };

            sf::RenderWindow _window;
            sf::Texture _texture;
            sf::Sprite _sprite;

        public:
            Sfml(const int imageWidth, const int imageHeight, std::vector<uint8_t> pixels);

            bool isOpen() const override;
            std::vector<RaytracerEvent> processEvents() override;
            void update(const std::vector<uint8_t> &pixels) override;
            void display() override;
            void close() override;
    };
}