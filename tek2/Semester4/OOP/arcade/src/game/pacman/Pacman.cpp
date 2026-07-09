/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Pacman
*/

#include "Pacman.hpp"

void Pacman::initMap()
{
    std::ifstream mapFile("assets/maps/Pacman/Map.txt");
    if (!mapFile.is_open())
    {
        std::cerr << "ERROR: Unable to open map file!" << std::endl;
        exit(1);
    }

    _map = std::vector<std::vector<MapCell>>(HEIGHT, std::vector<MapCell>(WIDTH, MapCell(' ', MapCell::CellColor::DEFAULT)));

    std::string line;
    int row = 0;
    while (std::getline(mapFile, line) && row < HEIGHT)
    {
        for (int col = 0; col < WIDTH && col < int(line.size()); ++col)
        {
            char cell = line[col];
            MapCell::CellColor color = MapCell::CellColor::GREEN;

            if (cell == '#')
                color = MapCell::CellColor::MAGENTA;
            else if (cell == '.')
                color = MapCell::CellColor::WHITE;

            _map[row][col] = MapCell(cell, color);
        }
        ++row;
    }

    mapFile.close();

    if (row == 0 || _map[0].empty())
    {
        std::cerr << "ERROR: _map is not initialized properly!" << std::endl;
        exit(1);
    }
}

void Pacman::spawnEnemies()
{
    _enemies.clear();
    _enemyDirections.clear();

    static const std::vector<std::pair<int, int>> directions = {
        {0, -1},  // UP
        {1, 0},   // RIGHT
        {0, 1},   // DOWN
        {-1, 0}   // LEFT
    };

    // Add enemies with random starting directions
    std::vector<std::pair<int, int>> positions = {
        {10, 10}, {17, 16}, {26, 17}, {38, 34}, {5, 25}
    };

    for (const auto& pos : positions)
    {
        _enemies.push_back(pos);
        _enemyDirections.push_back(directions[rand() % directions.size()]);
    }
}

void Pacman::init()
{
    initMap();

    _pacman = {4, 19};
    _score = 0;
    _scoreSaved = false;

    spawnPoints();
    spawnEnemies();

    _direction = UP;
}

void Pacman::spawnPoints()
{
    _points.clear();
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            if (_map[y][x]._c == '.')
            {
                _points.emplace_back(x, y);
            }
        }
    }
}

void Pacman::updateMap()
{
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            if (_map[y][x]._c != '#' && _map[y][x]._c != '.')
            {
                _map[y][x] = MapCell(' ', MapCell::CellColor::DEFAULT);
            }
            if (_map[y][x]._c == '#')
            {
                _map[y][x] = MapCell('#', MapCell::CellColor::MAGENTA);
            }
        }
    }

    _map[_pacman.second][_pacman.first] = MapCell('o', MapCell::CellColor::LIGHT_GREEN);

    for (const std::pair<int, int>& point : _points)
    {
        _map[point.second][point.first] = MapCell('.', MapCell::CellColor::BLUE);
    }

    for (const std::pair<int, int>& enemy : _enemies)
    {
        _map[enemy.second][enemy.first] = MapCell('E', MapCell::CellColor::RED);
    }
}

void Pacman::move()
{
    int x = _pacman.first + _direction.first;
    int y = _pacman.second + _direction.second;

    if (_map[y][x]._c == '#')
    {
        _direction = BLOCKED;
        return;
    }

    _pacman.first = _pacman.first + _direction.first;
    _pacman.second = _pacman.second + _direction.second;

    if (_pacman.first > 39 || _pacman.first < 0 || _pacman.second > 39 || _pacman.second < 0)
    {
        _over = true;
        return;
    }

    for (std::pair<int, int> enemy : _enemies)
    {
        if (_pacman == enemy)
        {
            _over = true;
            _direction = BLOCKED;
            _enemies.clear();
            return;
        }
    }

    if (eatPoints(_pacman))
    {
        _score++;
        if (_points.empty())
        {
            _over = true;
            _direction = BLOCKED;
            _enemies.clear();
            return;
        }
    }
}

void Pacman::moveEnemies()
{
    static const std::vector<std::pair<int, int>> directions = {
        {0, -1},
        {1, 0},
        {0, 1},
        {-1, 0}
    };

    for (size_t i = 0; i < _enemies.size(); ++i)
    {
        auto& enemy = _enemies[i];
        auto& dir = _enemyDirections[i];

        int newX = enemy.first + dir.first;
        int newY = enemy.second + dir.second;

        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && _map[newY][newX]._c != '#')
        {
            enemy.first = newX;
            enemy.second = newY;
        }
        else
        {
            int dirIndex = 0;
            for (; dirIndex < 4; ++dirIndex)
            {
                if (directions[dirIndex] == dir)
                {
                    break;
                }
            }

            bool turnRight = rand() % 2;
            int newDirIndex = (dirIndex + (turnRight ? 1 : 3)) % 4;
            std::pair<int, int> newDir = directions[newDirIndex];

            newX = enemy.first + newDir.first;
            newY = enemy.second + newDir.second;

            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && _map[newY][newX]._c != '#')
            {
                dir = newDir;
                enemy.first = newX;
                enemy.second = newY;
            }
        }
    }
}

bool Pacman::eatPoints(std::pair<int, int> head)
{
    for (auto it = _points.begin(); it != _points.end(); ++it)
    {
        if (*it == head)
        {
            _points.erase(it);
            return true;
        }
    }
    return false;
}
