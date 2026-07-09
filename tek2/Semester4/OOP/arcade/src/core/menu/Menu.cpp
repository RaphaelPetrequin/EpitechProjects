/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Menu
*/

#include <iostream>

#include "Menu.hpp"

#define DEL '$'

void Menu::setBestScores()
{
    for (size_t index = 0; index < _gameNames.size(); index++)
    {
        FILE *file = fopen(("scores/" + _gameNames[index] + ".txt").c_str(), "r");
        if (file == nullptr)
        {
            continue;;
        }
        _bestGamesScores[index].clear();
        for (int i = 0; i < 10; i++)
        {
            char name[100];
            char score[100];
            if (fscanf(file, "%s %s", name, score) != 2)
            {
                break;
            }
            _bestGamesScores[index].push_back({name, score});
        }
        fclose(file);
    }
}

void Menu::init()
{
    _paused = false;
    _over = false;
    _running = true;
    _isUpdated = false;
    _lastUpdate = 0;

    setBestScores();
}

Menu::Menu(std::vector<std::string> gameNames, std::vector<std::string> graphicNames)
{
    _name = "Undefined";
    _gameNames = gameNames;
    _graphicNames = graphicNames;
    _bestGamesScores.resize(_gameNames.size());

    init();
}

void Menu::handleEvent(std::vector<Event> gameEvents)
{
    for (const Event & event : gameEvents)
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
                        handleHover(-1);
                        break;
                    case KeyCode::DOWN_ARROW:
                        handleHover(1);
                        break;
                    case KeyCode::RIGHT_ARROW:
                        _selectedTab = _selectedTab >= 2 ? _selectedTab : _selectedTab + 1;
                        break;
                    case KeyCode::LEFT_ARROW:
                        _selectedTab = _selectedTab < 1 ? _selectedTab : _selectedTab - 1;
                        break;
                    case KeyCode::SPACE:
                        handleSelection();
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

void Menu::handleHover(int upDown)
{
    switch (_selectedTab)
    {
    case 0:
        _hoverGame = (_hoverGame + upDown + _gameNames.size()) % _gameNames.size();
        break;
    case 1:
        _hoverGraphic = (_hoverGraphic + upDown + _graphicNames.size()) % _graphicNames.size();
        break;
    default:
        break;
    }
}

void Menu::handleSelection()
{
    switch (_selectedTab)
    {
        case 0:
            _selectedGame = _hoverGame;
            break;
        case 1:
            _selectedGraphic = _hoverGraphic;
            break;
        default:
            break;
    }
}

void Menu::handleInput()
{
    if (_selectedTab == 2)
    {
        if (_key != '\0')
        {
            if (_key == DEL && !_name.empty())
            {
                _name.pop_back();
            }
            else if (_name.size() <= 15)
            {
                _name += _key;
            }
            _key = '\0';
        }
    }
}

void Menu::update(float elapsedTime)
{
    if (elapsedTime - _lastUpdate > 0.06)
    {
        _lastUpdate = elapsedTime;
        _isUpdated = true;

        handleInput();
    }
    else
    {
        _isUpdated = false;
    }
}

void Menu::display(std::shared_ptr<IGraphical> graphical)
{
    if (!_isUpdated)
    {
        graphical->render();
    }
    else
    {
        graphical->clear();
        if (_selectedTab == 2)
        {
            graphical->drawMenu(_gameNames, _graphicNames, _selectedGame, _selectedGraphic, -1, -1, _name);
        }
        else
        {
            graphical->drawMenu(_gameNames, _graphicNames, _selectedGame, _selectedGraphic, _hoverGame, _hoverGraphic, _name);
        }

        std::vector<std::string> bestScores;
        for (const std::pair<std::string, std::string> &score : _bestGamesScores[_selectedGame])
        {
            bestScores.push_back(score.first + " : " + score.second);
        }
        graphical->drawBestScore(bestScores);
        graphical->render();
    }
}
