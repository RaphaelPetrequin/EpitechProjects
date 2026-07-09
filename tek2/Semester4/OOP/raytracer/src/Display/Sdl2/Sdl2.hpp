/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Sdl.hpp
*/

#pragma once

#include "IDisplay.hpp"
#include <SDL2/SDL.h>
#include <vector>
#include <cstdint>
#include <unordered_map>

namespace display
{
    class Sdl2 : public IDisplay
    {
        private:
            const std::unordered_map<SDL_Keycode, IDisplay::RaytracerEvent> _keyMap = {
                {SDLK_UP, IDisplay::RaytracerEvent::MOVE_Y_POS},
                {SDLK_DOWN, IDisplay::RaytracerEvent::MOVE_Y_NEG},
                {SDLK_LEFT, IDisplay::RaytracerEvent::MOVE_X_POS},
                {SDLK_RIGHT, IDisplay::RaytracerEvent::MOVE_X_NEG},
                {SDLK_w, IDisplay::RaytracerEvent::MOVE_Z_POS},
                {SDLK_s, IDisplay::RaytracerEvent::MOVE_Z_NEG},
            };

            const std::unordered_map<SDL_Keycode, IDisplay::RaytracerEvent> _rotateKeyMap = {
                {SDLK_UP, IDisplay::RaytracerEvent::ROTATE_Y_POS},
                {SDLK_DOWN, IDisplay::RaytracerEvent::ROTATE_Y_NEG},
                {SDLK_LEFT, IDisplay::RaytracerEvent::ROTATE_X_POS},
                {SDLK_RIGHT, IDisplay::RaytracerEvent::ROTATE_X_NEG},
                {SDLK_w, IDisplay::RaytracerEvent::ROTATE_Z_POS},
                {SDLK_s, IDisplay::RaytracerEvent::ROTATE_Z_NEG},
            };

            SDL_Window *_window;
            SDL_Renderer *_renderer;
            SDL_Texture *_texture;

            int _width, _height;
            bool _open;

        public:
            Sdl2(const int imageWidth, const int imageHeight, std::vector<uint8_t> pixels);
            ~Sdl2() override;

            bool isOpen() const override;
            std::vector<RaytracerEvent> processEvents() override;
            void update(const std::vector<uint8_t> &pixels) override;
            void display() override;
            void close() override;
    };
}
