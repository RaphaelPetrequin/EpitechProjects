/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Sdl2
*/

#pragma once

#include <iostream>
#include <memory>
#include <vector>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "IGraphical.hpp"

class Sdl2 : public IGraphical
{
    private:
        SDL_Window *_window;
        SDL_Renderer *_renderer;
        SDL_Rect _mapBox;
        SDL_Rect _titleBox;
        SDL_Rect _scoreBox;
        TTF_Font *_font;
        std::vector<std::vector<SDL_Rect>> _mapCells;
        SDL_Texture* _texture;
        SDL_Rect _overBox;
        SDL_Color _gold = {255, 215, 0, 255};
        SDL_Color _white = {255, 255, 255, 255};

    private:
        void renderText(const std::string &text, TTF_Font *font, SDL_Color color, int x, int y);
        void drawGrid(int width, int height);
        void drawGameOrGraphics(
            int what, const std::vector<std::string> &items, int selected, int hover, int winWidth);
        void drawGameBindings(int winHeight);
        void drawPlayerName(const std::string &name, bool typing, int winWidth);

    public:
        Sdl2();
        ~Sdl2();
        void render() final;
        void clear() final;
        std::vector<Event> getEvents() final;
        void drawMap(const std::vector<std::vector<MapCell>> &cellMap) final;
        void drawGameOver(const std::vector<std::vector<MapCell>> &cellMap, const std::string &score) final;
        void drawTitle(const std::string &title) final;
        void drawScore(const std::string &score) final;
        void drawBestScore(const std::vector<std::string> &bestScores) final;
        void drawMenu(const std::vector<std::string> games, const std::vector<std::string> graphics,
            int selectedGame, int selectedGraphic, int hoverGame, int hoverGraphic,
            std::string userName) final;
};
