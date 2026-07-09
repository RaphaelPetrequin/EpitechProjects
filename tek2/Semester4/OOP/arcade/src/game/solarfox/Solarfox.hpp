/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Solarfox
*/

#pragma once

#include <iostream>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <set>

#include "AGame.hpp"

#define UP {0, -1}
#define RIGHT {1, 0}
#define DOWN {0, 1}
#define LEFT {-1, 0}
#define OBSTACLES 10

class Solarfox : public AGame
{
    private:
        void init();
        void move();
        void handlePlayerShots();
        void handleEnemiesShots();
        void updateMap();
        bool gotHit(std::pair<int, int>);
        void setPairTo(int first, int second, std::pair<int, int>& pair);
        std::vector<std::pair<int, int>> generateObstacles(int width, int height, int count, std::pair<int, int> player);

    public:
        Solarfox();
        ~Solarfox() = default;

        void update(float elapsedTime) final;
        void handleEvent(std::vector<Event> gameEvents) final;
        void display(std::shared_ptr<IGraphical> graphical) final;

    private:
        int _update = 0;
        int _score;
        bool _goFast = false;
        bool _titleDrawed;
        bool _scoreSaved;
        std::pair<int, int> _player;
        std::pair<int, int> _playerShots;
        std::pair<int, int> _originalPlayerShots;
        std::pair<int, int> _shotDirection;
        std::pair<int, int> _direction;
        bool _isShooting;
        std::vector<bool> _enemyIsShooting;
        std::vector<std::pair<int, int>> _enemy;
        std::vector<std::pair<int, int>> _enemyDirection;
        std::vector<std::pair<int, int>> _enemyShots;
        std::vector<std::pair<int, int>> _enemyShotsDirection;
        std::vector<std::pair<int, int>> _obstacles;
};
