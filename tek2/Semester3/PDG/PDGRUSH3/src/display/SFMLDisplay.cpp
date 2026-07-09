/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** SfmlDisplay.cpp
*/

#include "SFMLDisplay.hpp"
#include "helper/SFMLPrinter.hpp"
#include "Krell.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>

SFMLDisplay::SFMLDisplay(std::array<IModule *, 7> modules) : IDisplay(SFML, modules), window(sf::VideoMode(800, 950), "SFML Display", sf::Style::Titlebar | sf::Style::Close) {
    if (!font.loadFromFile("assets/arial.ttf")) {
        std::cerr << "Error loading font!\n";
    }
    text.setFont(font);
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::White);
    width = window.getSize().x;
    height = window.getSize().y;
    selectedModule = 0;
}

SFMLDisplay::~SFMLDisplay() {
    window.close();
}

void SFMLDisplay::runLoop() {
    window.clear();
    updateText();
    window.draw(text);
    window.display();
}

void SFMLDisplay::run() {
    while (window.isOpen()) {
        handleEvent();
        runLoop();
        sf::sleep(sf::milliseconds(1000));
    }
}

void SFMLDisplay::handleEvent() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Up) {
                displayHandleEvent(UP);
            }
            if (event.key.code == sf::Keyboard::Down) {
                displayHandleEvent(DOWN);
            }
            if (event.key.code == sf::Keyboard::Right) {
                displayHandleEvent(RIGHT);
            }
            if (event.key.code == sf::Keyboard::Left) {
                displayHandleEvent(LEFT);
            }
            if (event.key.code == sf::Keyboard::Return) {
                displayHandleEvent(CLOSE);
            }
            if (event.key.code == sf::Keyboard::D) {
                displayHandleEvent(DETAILS);
            }
            if (event.key.code == sf::Keyboard::M) {
                Krell::switchDisplayMode();
                window.close();
            }
            if (event.key.code == sf::Keyboard::Q) {
                window.close();
            }
        }
    }
}

void SFMLDisplay::updateText() {
    std::string info;

    if (_displayDetails) {
        info = "\nDetails of: " + _modules[selectedModule]->getTitle() + "\n\n";
        info += _modules[selectedModule]->getDetails(width / 8);
        info += "\n\nPress d to close details";
        text.setString(info);
        _modules[selectedModule]->update();
        return;
    }

    for (int i = 0; i < 7; i++) {
        std::string title = SFMLPrinter::printTitle(_modules[i]->getTitle(), i == selectedModule, width / 11.3, !_modules[i]->isEnabled());
        info += title + "\n";
        if (!_modules[i]->isEnabled()) continue;
        info += _modules[i]->getInformations(width/5.6) + "\n";
        _modules[i]->update();
    }
    text.setString(info);
}
