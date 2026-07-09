/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Sfml.cpp
*/

#include "Sfml.hpp"

namespace display
{
    Sfml::Sfml(const int imageWidth, const int imageHeight, std::vector<uint8_t> pixels)
    {
        _window.create(sf::VideoMode(imageWidth, imageHeight), "RayTracer - SFML");
        _texture.create(imageWidth, imageHeight);
        _texture.update(pixels.data());
        _sprite.setTexture(_texture);
    }

    bool Sfml::isOpen() const
    {
        return _window.isOpen();
    }

    std::vector<IDisplay::RaytracerEvent> Sfml::processEvents()
    {
        sf::Event event;
        sf::Keyboard::Key key;
        std::vector<IDisplay::RaytracerEvent> events;

        while (_window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                _window.close();
            if (event.type == sf::Event::KeyPressed)
            {
                key = event.key.code;
                if (key == sf::Keyboard::Escape)
                    _window.close();
                bool isShiftPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);
                if (isShiftPressed) {
                    auto it = _rotateKeyMap.find(key);
                    if (it != _rotateKeyMap.end())
                        events.push_back(it->second);
                } else {
                    auto it = _keyMap.find(key);
                    if (it != _keyMap.end())
                        events.push_back(it->second);
                }
            }
        }
        return events;
    }

    void Sfml::update(const std::vector<uint8_t> &pixels)
    {
        _texture.update(pixels.data());
    }

    void Sfml::display()
    {
        _window.clear();
        _window.draw(_sprite);
        _window.display();
    }

    void Sfml::close()
    {
        _window.close();
    }
}
