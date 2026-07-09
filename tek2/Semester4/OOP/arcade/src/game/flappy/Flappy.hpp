/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Flappy
*/

#pragma once

#include <iostream>
#include <memory>
#include <cstdlib>
#include <ctime>

#include "AGame.hpp"

class Flappy : public AGame
{
    private:
        void init();
        void fly();
        void movePipes();
        void spawnPipe();
        void updateMap();
        void collisions();

    public:
        Flappy();
        ~Flappy() = default;

        void update(float elapsedTime) final;
        void handleEvent(std::vector<Event> gameEvents) final;
        void display(std::shared_ptr<IGraphical> graphical) final;

    private:
        std::vector<std::pair<int, int>> _bird;
        std::vector<std::pair<int, int>> _pipes;
        bool _isJumping;
        int _score;
        bool _scoreSaved;
};
