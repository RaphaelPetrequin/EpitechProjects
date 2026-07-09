/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** SfmlDisplay.hpp
*/

#pragma once
#include "IDisplay.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <string>

class SFMLDisplay : public IDisplay {
public:
    SFMLDisplay(std::array<IModule *, 7> _modules);
    ~SFMLDisplay() override;

    void run() override;
    void handleEvent();

private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Text text;
    int width, height;

    void runLoop();
    void updateText();
};
