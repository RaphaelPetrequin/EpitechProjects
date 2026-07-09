/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Snake
*/

#pragma once

#include <iostream>
#include <memory>
#include <cstdlib>
#include <ctime>

#include "AGame.hpp"

#define UP {0, -1}
#define RIGHT {1, 0}
#define DOWN {0, 1}
#define LEFT {-1, 0}
#define NB_APPLES 10

class Snake : public AGame
{
    private:
        void init();
        void move();
        void updateMap();
        void spawnApple();
        bool eatApple(std::pair<int, int>);
        bool eatItself(std::pair<int, int>);

    public:
        Snake();
        ~Snake() = default;

        void update(float elapsedTime) final;
        void handleEvent(std::vector<Event> gameEvents) final;
        void display(std::shared_ptr<IGraphical> graphical) final;

    private:
        int _score;
        bool _scoreSaved;
        std::vector<std::pair<int, int>> _snake;
        std::vector<std::pair<int, int>> _apples;
        std::pair<int, int> _direction;
};
