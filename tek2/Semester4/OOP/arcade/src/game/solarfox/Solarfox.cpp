/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Solarfox
*/

#include "Solarfox.hpp"


void Solarfox::setPairTo(int first, int second, std::pair<int, int>& pair)
{
    pair.first = first;
    pair.second = second;
}

std::vector<std::pair<int, int>> Solarfox::generateObstacles(int width, int height, int count, std::pair<int, int> player)
{
    std::set<std::pair<int, int>> obstacles;
    std::srand(std::time(nullptr));

    while (obstacles.size() < static_cast<std::size_t>(count))
    {
        int x = std::rand() % width;
        int y = std::rand() % height;

        if (abs(x - player.first) > 3 && abs(y - player.second) > 3 && x >= 5 && y >= 5)
        {
            obstacles.insert({x, y});
        }
    }

    return std::vector<std::pair<int, int>>(obstacles.begin(), obstacles.end());
}


void Solarfox::move()
{
    std::pair<int, int> player = _player;

    player.first += _direction.first;
    player.second += _direction.second;

    if (gotHit(player))
    {
        _over = true;
    }
    else
    {
        _player = player;
    }

    for (size_t i = 0; i < _enemy.size(); i++)
    {
        if ((i < 2 && (_enemy[i].second == 39 || _enemy[i].second == 0))
        || (i >= 2 && (_enemy[i].first == 39 || _enemy[i].first == 0)))
        {
            _enemyDirection[i] = {-_enemyDirection[i].first, -_enemyDirection[i].second};
        }
        _enemy[i].first += _enemyDirection[i].first;
        _enemy[i].second += _enemyDirection[i].second;
    }
}

void Solarfox::handleEnemiesShots()
{
    _enemyIsShooting[rand() % 4] = true;
    for (int i = 0; i < 4; i++)
    {
        if (_enemyIsShooting[i])
        {
            if (_enemyShots[i] == std::pair<int, int>{-1, -1})
            {
                int x = _enemy[i].first + _enemyShotsDirection[i].first;
                int y = _enemy[i].second + _enemyShotsDirection[i].second;
                if (i == 0)
                {
                    x += 1;
                }
                if (i == 2)
                {
                    y += 1;
                }
                setPairTo(x, y, _enemyShots[i]);
            }
            else
            {
                int newX = _enemyShots[i].first + _enemyShotsDirection[i].first;
                int newY = _enemyShots[i].second + _enemyShotsDirection[i].second;

                if (newX >= 38 || newY >= 38 || newX < 2 || newY < 2)
                {
                    _enemyIsShooting[i] = false;
                    setPairTo(-1, -1, _enemyShots[i]);
                }
                else
                {
                    setPairTo(newX, newY, _enemyShots[i]);
                }
            }
        }
    }
}

bool Solarfox::gotHit(std::pair<int, int> player)
{
    if (player.first >= 38 || player.first < 2 || player.second >= 38 || player.second < 2)
    {
        return true;
    }

    for (auto pos = _obstacles.begin(); pos != _obstacles.end(); pos++)
    {
        if (*pos == player)
        {
            return true;
        }
    }

    for (int pos = 0; pos < 4; pos++)
    {
        if (_enemyShots[pos] == player)
        {
            return true;
        }
    }

    return false;
}

void Solarfox::handlePlayerShots()
{
    if (_isShooting)
    {
        if (_playerShots == std::pair<int, int>{-1, -1})
        {
            int x = _player.first + _direction.first;
            int y = _player.second + _direction.second;

            setPairTo(x, y, _playerShots);
            setPairTo(x, y, _originalPlayerShots);
            setPairTo(_direction.first, _direction.second, _shotDirection);
        }
        else
        {
            int newX = _originalPlayerShots.first - _playerShots.first;
            int newY = _originalPlayerShots.second - _playerShots.second;

            if (abs(newX) >= 2 || abs(newY) >= 2)
            {
                _isShooting = false;
                setPairTo(-1, -1, _playerShots);
                setPairTo(-1, -1, _originalPlayerShots);
            }
            else
            {
                int dirX = _shotDirection.first + _playerShots.first;
                int dirY = _shotDirection.second + _playerShots.second;
                setPairTo(dirX, dirY, _playerShots);
            }
        }
    }
    for (auto it = _obstacles.begin(); it != _obstacles.end();)
    {
        if (*it == _playerShots)
        {
            _isShooting = false;
            setPairTo(-1, -1, _playerShots);
            setPairTo(-1, -1, _originalPlayerShots);
            it = _obstacles.erase(it);
            _score++;
            break;
        }
        else
        {
            ++it;
        }
    }
    for (size_t index = 0; index < _enemyShots.size(); index++)
    {
        if (_enemyShots[index] == _playerShots && _enemyShots[index] != std::pair<int, int>{-1, -1})
        {
            _isShooting = false;
            setPairTo(-1, -1, _playerShots);
            setPairTo(-1, -1, _originalPlayerShots);
            setPairTo(-1, -1, _enemyShots[index]);
            _enemyIsShooting[index] = false;
            _score++;
        }
    }
}
