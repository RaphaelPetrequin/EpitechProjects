/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Sfml.hpp
*/

#pragma once

#include <iostream>
#include <SFML/Graphics.hpp>

#include "IGraphical.hpp"

class Sfml : public IGraphical
{
    private:
        sf::RenderWindow _window;
        std::vector<std::vector<sf::RectangleShape>> _map;
        sf::RectangleShape _mapBox;
        std::vector<sf::RectangleShape> _scoresBox;
        sf::Font _font;
        sf::RectangleShape _overBox;
        sf::Text _whiteText;
        sf::Text _yellowText;
        bool _canRender;

    private:
        void drawGrid();
        void drawGameOrGraphics(
            int what, const std::vector<std::string> &item, int selected, int hover);
        void drawGameBindings();
        void drawPlayerName(const std::string &playerName, bool typing);

    public:
        Sfml();
        ~Sfml();
        void render() final;
        void clear() final;
        std::vector<Event> getEvents() final;
        void drawMap(const std::vector<std::vector<MapCell>> &cellMap) final;
        void drawGameOver(const std::vector<std::vector<MapCell>> &cellMap, const std::string &score) final;
        void drawTitle(const std::string &title) final;
        void drawScore(const std::string &score) final;
        void drawBestScore(const std::vector<std::string> &bestScores) final;
        void drawMenu(
            const std::vector<std::string> games, const std::vector<std::string> graphics,
            int selectedGame, int selectedGraphic, int hoverGame, int hoverGraphic,
            std::string playerName) final;
};
