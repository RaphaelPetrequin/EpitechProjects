/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Arcade
*/

#include <chrono>
#include <iostream>
#include <algorithm>

#include "Arcade.hpp"
#include "PathExceptions.hpp"
#include "Menu.hpp"

#define clock std::chrono::_V2::system_clock::time_point
#define fileSystem const std::filesystem::__cxx11::directory_entry

Arcade::Arcade(const std::string& graphicPath)
{
    loadLibs();
    if (graphicPath.empty() || _gamePaths.empty())
    {
        throw PathException("No graphical or game library", HERE);
    }

    auto it = std::find(_graphicPaths.begin(), _graphicPaths.end(), graphicPath);
    if (it == _graphicPaths.end())
    {
        throw PathException("Invalid graphical library path: " + graphicPath, HERE);
    }
    loadGraphic(graphicPath);

    _menu = std::make_unique<Menu>(_gameNames, _graphicNames);
    _currentGame =  std::shared_ptr<IGame> (_menu);
}

Arcade::~Arcade()
{
    if (_currentGame)
    {
        _currentGame.reset();
    }
    if (_currentGraphic)
    {
        _currentGraphic.reset();
    }
    if (_gameLoader)
    {
        _gameLoader.reset();
    }
    if (_graphicLoader)
    {
        _graphicLoader.reset();
    }
}

void Arcade::handleEvent(std::vector<Event> gameEvents)
{
    for (const Event & event : gameEvents)
    {
        switch (event.getType())
        {
            case EventType::SWITCH_GRAPHICS:
                switchGraphical();
                break;
            case EventType::SWITCH_GAMES:
                switchGame();
                break;
            case EventType::KEY_PRESSED:
                switch (event.getKeyCode())
                {
                    case KeyCode::TYPING:
                        _menu->setKey(event.getKey());
                        break;
                    case KeyCode::ENTER:
                        handleStart();
                        break;
                    default:
                        break;
                }
            default:
                break;
        }
    }
}

void Arcade::handleStart()
{
    _currentGraphicIndex = _menu->getSelectedGraphic();
    _currentGameIndex = _menu->getSelectedGame();
    loadGraphic(_graphicPaths[_currentGraphicIndex]);
    loadGame(_gamePaths[_currentGameIndex]);
}

void Arcade::run()
{
    if (_currentGraphic == nullptr || _currentGame == nullptr)
    {
        return;
    }

    clock startTime = std::chrono::high_resolution_clock::now();
    while (_currentGame->isRunning())
    {
        clock nowTime = std::chrono::high_resolution_clock::now();
        float elapsedTime = std::chrono::duration<float>(nowTime - startTime).count();

        std::vector<Event> events = _currentGraphic->getEvents();
        handleEvent(events);

        _currentGame->handleEvent(events);
        _currentGame->update(elapsedTime);
        _currentGame->display(_currentGraphic);

        handleMenu();
    }
}

void Arcade::switchGraphical()
{
    _currentGraphicIndex = (_currentGraphicIndex + 1) % _graphicNames.size();
    loadGraphic(_graphicPaths[_currentGraphicIndex]);
}

void Arcade::switchGame()
{
    _currentGameIndex = (_currentGameIndex + 1) % _gameNames.size();
    loadGame(_gamePaths[_currentGameIndex]);
}

void Arcade::loadLibs()
{
    for (fileSystem& entry : std::filesystem::directory_iterator("lib/"))
    {
        if (entry.path().extension() != ".so")
        {
            continue;
        }

        const std::string path = entry.path().string();
        try
        {
            DLLoader<IGame> gameLoader(path);
            std::string name = gameLoader.getName("GameName");
            if (!name.empty())
            {
                _gameNames.push_back(name);
                _gamePaths.push_back(path);
                continue;
            }
        }
        catch (const std::exception&) {}

        try
        {
            DLLoader<IGraphical> graphicLoader(path);
            std::string name = graphicLoader.getName("GraphicName");
            if (!name.empty())
            {
                _graphicNames.push_back(name);
                _graphicPaths.push_back(path);
            }
        }
        catch (const std::exception&)
        {
            std::cerr << "Invalid Library: " << path << std::endl;
        }
    }
}


void setCurrentIndex(int &_currentIndex, std::string name, std::vector<std::string> names)
{
    for (size_t index = 0; index < names.size(); index++)
    {
        if (names[index] == name)
        {
            _currentIndex = index;
        }
    }
}

void Arcade::loadGraphic(const std::string& path)
{
    try
    {
        if (_currentGraphic)
        {
            _currentGraphic.reset();
        }
        if (_graphicLoader)
        {
            _graphicLoader.reset();
        }
        _graphicLoader = std::make_unique<DLLoader<IGraphical>>(path);
        _currentGraphic = std::shared_ptr<IGraphical>(_graphicLoader->getInstance());
        setCurrentIndex(_currentGraphicIndex, _graphicLoader->getName("GraphicName"), _graphicNames);
    }
    catch (const std::exception& e)
    {
        throw PathException(e.what(), HERE);
    }
}

void Arcade::loadGame(const std::string& path)
{
    try
    {
        if (_currentGame)
        {
            _currentGame.reset();
        }
        if (_gameLoader)
        {
            _gameLoader.reset();
        }
        _gameLoader = std::make_unique<DLLoader<IGame>>(path);
        _currentGame = std::shared_ptr<IGame>(_gameLoader->getInstance());
        _currentGame->setUserName(_menu->getName());
        setCurrentIndex(_currentGameIndex, _currentGame->getName(), _gameNames);
    }
    catch (const std::exception& e)
    {
        throw PathException(e.what(), HERE);
    }
}

void Arcade::handleMenu()
{
    if (!_currentGame->isRunning())
    {
        if (_currentGame->getName() == "Menu")
        {
            return;
        }
        else
        {
            if (_currentGame)
            {
                _currentGame.reset();
            }
            if (_gameLoader)
            {
                _gameLoader.reset();
            }
            _menu->setBestScores();
            _currentGame =  std::shared_ptr<IGame> (_menu);
        }
    }
}
