/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Core.cpp
*/

#include "Pacman.hpp"

static std::unique_ptr<Pacman> game;

void __attribute__((constructor)) init()
{
    game = std::make_unique<Pacman>();
}

void __attribute__((destructor)) cleanup()
{
    game.reset();
}

extern "C"
{
    const char *GameName()
    {
        return "Pacman";
    }

    IGame* getInstance()
    {
        if (!game)
        {
            game = std::make_unique<Pacman>();
        }
        return game.release();
    }
}

Pacman::Pacman()
    : AGame("Pacman")
{
    init();
}

void Pacman::update(float elapsedTime)
{

    if (!_over && elapsedTime - _lastUpdate > 0.20)
    {
        _lastUpdate = elapsedTime;
        _isUpdated = true;
        moveEnemies();
        move();
        updateMap();
    }
    else
    {
        _isUpdated = false;
    }

}

void Pacman::handleEvent(std::vector<Event> gameEvents)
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

void Pacman::display(std::shared_ptr<IGraphical> graphical)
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

        std::vector<std::string> bestScores;
        for (const std::pair<std::string, std::string> &score : _bestScores)
        {
            bestScores.push_back(score.first + " : " + score.second);
        }
        graphical->drawBestScore(bestScores);
        graphical->render();
    }
}
