/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Core.cpp
*/

#include "Flappy.hpp"

static std::unique_ptr<Flappy> game;

void __attribute__((constructor)) init()
{
    game = std::make_unique<Flappy>();
}

void __attribute__((destructor)) cleanup()
{
    game.reset();
}

extern "C"
{
    const char *GameName()
    {
        return "Flappy";
    }

    IGame* getInstance()
    {
        if (!game)
        {
            game = std::make_unique<Flappy>();
        }
        return game.release();
    }
}

void Flappy::init()
{
    _bird = {{5, 20}, {6, 20}, {5, 21}, {6, 21}};

    _isJumping = false;
    _score = 0;
    _scoreSaved = false;
    _pipes.clear();
}

Flappy::Flappy()
    : AGame("Flappy")
{
    _map = std::vector<std::vector<MapCell>>(HEIGHT, std::vector<MapCell>(WIDTH, MapCell(' ', MapCell::CellColor::DEFAULT)));

    if (_map.empty() || _map[0].empty())
    {
        std::cerr << "ERROR: _map is not initialized properly!" << std::endl;
        exit(84);
    }

    init();
}

void Flappy::update(float elapsedTime)
{
    if (elapsedTime - _lastUpdate > 0.16)
    {
        _lastUpdate = elapsedTime;
        _isUpdated = true;

        if (!_over)
        {
            spawnPipe();
            fly();
            movePipes();
            collisions();
            updateMap();
        }
    }
    else
    {
        _isUpdated = false;
    }
}

void Flappy::handleEvent(std::vector<Event> gameEvents)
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
                    _isJumping = true;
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

void Flappy::display(std::shared_ptr<IGraphical> graphical)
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

void Flappy::updateMap()
{
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            _map[y][x] = MapCell(' ', MapCell::CellColor::DEFAULT);
        }
    }

    for (std::pair<int, int>& pipe : _pipes)
    {
        _map[pipe.second][pipe.first] = MapCell(' ', MapCell::CellColor::GREEN);
    }

    for (std::pair<int, int>& bird : _bird)
    {
        int x = bird.first, y = bird.second;

        if (y > 39 || y < 0)
        {
            _over = true;
        }
        else
        {
            _map[y][x] = MapCell(' ', MapCell::CellColor::RED);
        }
    }
}
