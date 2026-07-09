/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Sdl2.cpp
*/

#include "Sdl2.hpp"
#include <stdexcept>

namespace display
{
    Sdl2::Sdl2(const int imageWidth, const int imageHeight, std::vector<uint8_t> pixels)
        : _window(nullptr), _renderer(nullptr), _texture(nullptr), _width(imageWidth), _height(imageHeight), _open(true)
    {
        SDL_Init(SDL_INIT_VIDEO);

        _window = SDL_CreateWindow("RayTracer - SDL2", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, imageWidth, imageHeight, SDL_WINDOW_SHOWN);

        _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED);

        _texture = SDL_CreateTexture(_renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, imageWidth, imageHeight);

        SDL_UpdateTexture(_texture, nullptr, pixels.data(), imageWidth * 4);
    }

    Sdl2::~Sdl2()
    {
        if (_texture)
        {
            SDL_DestroyTexture(_texture);
        }
        if (_renderer)
        {
            SDL_DestroyRenderer(_renderer);
        }
        if (_window)
        {
            SDL_DestroyWindow(_window);
        }

        SDL_Quit();
    }

    bool Sdl2::isOpen() const
    {
        return _open;
    }

    std::vector<IDisplay::RaytracerEvent> Sdl2::processEvents()
    {
        SDL_Event event;
        SDL_Keycode key;
        std::vector<IDisplay::RaytracerEvent> events;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                _open = false;
            if (event.type == SDL_KEYDOWN)
            {
                key = event.key.keysym.sym;
                if (key == SDLK_ESCAPE)
                    _open = false;
                bool isShiftPressed = SDL_GetModState() & KMOD_SHIFT;
                if (isShiftPressed)
                {
                    auto it = _rotateKeyMap.find(key);
                    if (it != _rotateKeyMap.end())
                        events.push_back(it->second);
                }
                else
                {
                    auto it = _keyMap.find(key);
                    if (it != _keyMap.end())
                        events.push_back(it->second);
                }
            }
        }
        return events;
    }

    void Sdl2::update(const std::vector<uint8_t> &pixels)
    {
        SDL_UpdateTexture(_texture, nullptr, pixels.data(), _width * 4);
    }
    void Sdl2::display()
    {
        SDL_RenderClear(_renderer);
        SDL_RenderCopy(_renderer, _texture, nullptr, nullptr);
        SDL_RenderPresent(_renderer);
    }
    void Sdl2::close()
    {
        _open = false;
    }
}
