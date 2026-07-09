/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Core.cpp
*/

#include "Snake.hpp"

static std::unique_ptr<Snake> game;

void __attribute__((constructor)) init()
{
    game = std::make_unique<Snake>();
}

void __attribute__((destructor)) cleanup()
{
    game.reset();
}

extern "C"
{
    const char *GameName()
    {
        return "Snake";
    }

    IGame* getInstance()
    {
        if (!game)
        {
            game = std::make_unique<Snake>();
        }
        return game.release();
    }
}

void Snake::init()
{
    _snake = {{2, 19}, {3, 19}, {4, 19}, {5, 19}};
    _score = 0;
    _scoreSaved = false;

    spawnApple();

    _direction = RIGHT;
}

Snake::Snake()
    : AGame("Snake")
{
    _map = std::vector<std::vector<MapCell>>(HEIGHT, std::vector<MapCell>(WIDTH, MapCell(' ', MapCell::CellColor::DEFAULT)));

    if (_map.empty() || _map[0].empty())
    {
        std::cerr << "ERROR: _map is not initialized properly!" << std::endl;
        exit(1);
    }

    init();
}

void Snake::update(float elapsedTime)
{

    if (elapsedTime - _lastUpdate > 0.16)
    {
        _lastUpdate = elapsedTime;
        _isUpdated = true;
        if (!_over)
        {
            move();
            updateMap();
        }
    }
    else
    {
        _isUpdated = false;
    }

}

void Snake::updateMap()
{
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            _map[y][x] = MapCell(' ', MapCell::CellColor::DEFAULT);
        }
    }

    _map[_snake.back().second][_snake.back().first] = MapCell(' ', MapCell::CellColor::GREEN);
    for (size_t i = 0; i < _snake.size() - 1; i++)
    {
        _map[_snake[i].second][_snake[i].first] = MapCell(' ', MapCell::CellColor::LIGHT_GREEN);
    }

    for (const std::pair<int, int>& apple : _apples)
    {
        _map[apple.second][apple.first] = MapCell(' ', MapCell::CellColor::RED);
    }
}

void Snake::handleEvent(std::vector<Event> gameEvents)
{
    for (const Event& event : gameEvents)
    {
        switch (event.getType())
        {
            case EventType::QUIT:
                _running = false;
                break;
            case EventType::KEY_PRESSED:
                switch (event.getKeyCode())
                {
                    case KeyCode::UP_ARROW:
                        _direction = UP;
                        break;
                    case KeyCode::RIGHT_ARROW:
                        _direction = RIGHT;
                        break;
                    case KeyCode::DOWN_ARROW:
                        _direction = DOWN;
                        break;
                    case KeyCode::LEFT_ARROW:
                        _direction = LEFT;
                        break;
                    case KeyCode::SPACE:
                        if (_over)
                        {
                            init();
                            _over = false;
                            _scoreSaved = false;
                        }
                        break;
                    default:
                        break;
                }
                break;
            default:
                break;
        }
    }
}

std::vector<std::string> formatingBestScores(std::vector<std::pair<std::string, std::string>> _bestScores)
{
    std::vector<std::string> bestScores;

    for (const std::pair<std::string, std::string> &score : _bestScores)
    {
        bestScores.push_back(score.first + " : " + score.second);
    }

    return bestScores;
}

void Snake::display(std::shared_ptr<IGraphical> graphical)
{
    if (_over)
    {
        if (!_scoreSaved)
        {
            _scoreSaved = true;
            _saveBestScore(std::to_string(_score));
        }
        graphical->drawGameOver(_map, std::to_string(_score));
        graphical->drawTitle(_name);
        graphical->drawScore(std::to_string(_score));
        graphical->drawBestScore(formatingBestScores(_bestScores));
        graphical->render();
        return;
    }

    if (!_isUpdated)
    {
        graphical->render();
    }
    else
    {
        graphical->clear();
        graphical->drawMap(_map);
        graphical->drawTitle(_name);
        graphical->drawScore(std::to_string(_score));
        graphical->drawBestScore(formatingBestScores(_bestScores));
        graphical->render();
    }
}