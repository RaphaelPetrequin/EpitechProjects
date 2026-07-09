/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Pacman
*/

#pragma once

#include "AGame.hpp"

#include <iostream>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
#include <vector>

#define UP {0, -1}
#define RIGHT {1, 0}
#define DOWN {0, 1}
#define LEFT {-1, 0}
#define BLOCKED {0, 0}

class Pacman : public AGame
{
    private:
        void init();
        void move();
        void updateMap();
        bool eatPoints(std::pair<int, int>);
        bool eated(std::pair<int, int>);
        void spawnPoints();
        void spawnEnemies();
        void initMap();
        void moveEnemies();

    public:
        Pacman();
        ~Pacman() = default;

        void update(float elapsedTime) final;
        void handleEvent(std::vector<Event> gameEvents) final;
        void display(std::shared_ptr<IGraphical> graphical) final;
    
    private:
        int _score;
        bool _scoreSaved;
        std::pair<int, int> _pacman;
        std::vector<std::pair<int, int>> _points;
        std::pair<int, int> _direction;
        std::vector<std::pair<int, int>> _enemies;
        std::vector<std::pair<int, int>> _enemyDirections;
};
