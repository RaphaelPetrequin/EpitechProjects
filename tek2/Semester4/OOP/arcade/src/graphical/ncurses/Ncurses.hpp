/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Ncurses
*/

#pragma once

#include <iostream>
#include <vector>
#include <memory>
#include <map>
#include <ncurses.h>

#include "IGraphical.hpp"

class Ncurses : public IGraphical
{
    private:
        WINDOW *_window;
        WINDOW *_gameBox;
        WINDOW *_nameAndScoreBox;
        WINDOW *_bestScoreBox;

    public:
        Ncurses();
        ~Ncurses();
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
