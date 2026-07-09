/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Core.cpp
*/

#include "Solarfox.hpp"

static std::unique_ptr<Solarfox> game;

void __attribute__((constructor)) init()
{
    game = std::make_unique<Solarfox>();
}

void __attribute__((destructor)) cleanup()
{
    game.reset();
}

extern "C"
{
    const char *GameName()
    {
        return "Solarfox";
    }

    IGame* getInstance()
    {
        if (!game)
        {
            game = std::make_unique<Solarfox>();
        }
        return game.release();
    }
}

void Solarfox::init()
{
    _score = 0;
    _titleDrawed = false;
    _scoreSaved = false;
    _player = {19, 9};
    setPairTo(-1, -1, _playerShots);
    setPairTo(-1, -1, _originalPlayerShots);
    _direction = DOWN;
    _isShooting = false;
    _enemy = {{0, 19}, {39, 19}, {19, 0}, {19, 39}};
    _enemyShots = {{-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}};
    _enemyShotsDirection = {RIGHT, LEFT, DOWN, UP};
    _enemyDirection = {DOWN, UP, RIGHT, LEFT};
    _enemyIsShooting = {false, false, false, false};
    _obstacles = generateObstacles(WIDTH - 5, HEIGHT - 5, OBSTACLES, _player);
}

Solarfox::Solarfox()
    : AGame("Solarfox")
{
    _map = std::vector<std::vector<MapCell>>(HEIGHT, std::vector<MapCell>(WIDTH, MapCell(' ', MapCell::CellColor::DEFAULT)));

    if (_map.empty() || _map[0].empty())
    {
        std::cerr << "ERROR: _map is not initialized properly!" << std::endl;
        exit(1);
    }

    init();
}


std::vector<std::string> formatingBestScores(std::vector<std::pair<std::string, std::string>> _bestScores)
{
    std::vector<std::string> bestScores;

    for (const auto &score : _bestScores)
    {
        bestScores.push_back(score.first + " : " + score.second);
    }

    return bestScores;
}

void Solarfox::display(std::shared_ptr<IGraphical> graphical)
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

        if (_obstacles.empty())
        {
            _over = true;
        }
    }
}

void Solarfox::handleEvent(std::vector<Event> gameEvents)
{
    for (const Event & event : gameEvents)
    {
        switch (event.getType())
        {
            case EventType::QUIT:
                _running = false;
                break;
            case EventType::KEY_RELEASED:
                switch (event.getKeyCode())
                {
                    case KeyCode::COMMA:
                        _goFast = false;
                        break;
                    default:
                        break;
                }
                break;
            case EventType::KEY_PRESSED:
                switch (event.getKeyCode())
                {
                    case KeyCode::UP_ARROW:
                        if (_direction != std::pair<int, int>DOWN)
                        {
                            _direction = UP;
                        }
                        break;
                    case KeyCode::RIGHT_ARROW:
                        if (_direction != std::pair<int, int>LEFT)
                        {
                            _direction = RIGHT;
                        }
                        break;
                    case KeyCode::DOWN_ARROW:
                        if (_direction != std::pair<int, int>UP)
                        {
                            _direction = DOWN;
                        }
                        break;
                    case KeyCode::LEFT_ARROW:
                        if (_direction != std::pair<int, int>RIGHT)
                        {
                            _direction = LEFT;
                        }
                        break;
                    case KeyCode::COMMA:
                        _goFast = true;
                        break;
                    case KeyCode::SPACE:
                        if (!_over)
                        {
                            _isShooting = true;
                        }
                        else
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

void Solarfox::update(float elapsedTime)
{
    if (!_over)
    {
        if (elapsedTime - _lastUpdate >= 0.04f)
        {
            _update++;
            _lastUpdate = elapsedTime;
            _isUpdated = true;
            handlePlayerShots();
            updateMap();
            if (_goFast)
            {
                move();
            }
        }
        else
        {
            _isUpdated = false;
        }

        if (_update >= 3)
        {
            _update = 0;
            _goFast = false;
            move();
            handleEnemiesShots();
        }
    }
}

void Solarfox::updateMap()
{
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            if (x < 2 || y < 2 || x >= 38 || y >= 38)
            {
                _map[y][x] = MapCell(' ', MapCell::CellColor::BLUE);
            }
            else
            {
                _map[y][x] = MapCell(' ', MapCell::CellColor::DEFAULT);
            }
        }
    }

    _map[_player.second][_player.first] = MapCell(' ', MapCell::CellColor::GREEN);
    for (const std::pair<int, int> & enemy : _enemy)
    {
        _map[enemy.second][enemy.first] = MapCell(' ', MapCell::CellColor::RED);
    }
    for (const std::pair<int, int> & obstacle : _obstacles)
    {
        _map[obstacle.second][obstacle.first] = MapCell('=', MapCell::CellColor::BLUE);
    }

    if (_playerShots != std::pair<int, int>{-1, -1} && _isShooting == true)
    {
        if (_playerShots.second < 38)
        {
            _map[_playerShots.second][_playerShots.first] = MapCell(' ', MapCell::CellColor::LIGHT_GREEN);
        }
    }

    for (int i = 0; i < 4; i++)
    {
        if (_enemyShots[i] != std::pair<int, int>{-1, -1} && _enemyIsShooting[i] == true)
        {
            _map[_enemyShots[i].second][_enemyShots[i].first] = MapCell(' ', MapCell::CellColor::MAGENTA);
        }
    }
}
