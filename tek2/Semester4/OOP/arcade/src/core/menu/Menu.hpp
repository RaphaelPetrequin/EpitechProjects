/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Menu
*/

#pragma once

#include "IGame.hpp"
#include "MapCell.hpp"

class Menu : public IGame
{
    private:
        void init();
        void handleHover(int upDown);
        void handleSelection();
        void handleInput();

    public:
        Menu(std::vector<std::string> gameNames, std::vector<std::string> graphicNames);
        ~Menu() = default;

        void update(float elapsedTime) final;
        void handleEvent(std::vector<Event> gameEvents) final;
        void display(std::shared_ptr<IGraphical> graphical) final;

        void setBestScores();

        bool isPaused() const final { return _paused; }
        void setPaused(bool paused) final { _paused = paused; }
        bool isOver() const final { return _over; }
        void restart() final {}
        bool isRunning() const final { return _running; }
        std::string getName() const final { return _name; }
        void setName(char letter) { _name += letter; }
        void setUserName([[maybe_unused]] const std::string userName) final {};
        void setKey(char letter) { _key = letter; }

        int getSelectedGame() const { return _selectedGame; }
        int getSelectedGraphic() const { return _selectedGraphic; }
        void setGameNames(std::vector<std::string> gameNames) { _gameNames = gameNames; }
        void setGraphicNames(std::vector<std::string> graphicNames) { _graphicNames = graphicNames; }

    private:
        std::string _name;
        std::vector<std::string> _gameNames;
        std::vector<std::string> _graphicNames;
        std::vector<std::vector<std::pair<std::string, std::string>>> _bestGamesScores;
        int _selectedGame = 0;
        int _selectedGraphic = 0;
        int _hoverGame = 0;
        int _hoverGraphic = 0;
        int _selectedTab = 0;

        bool _paused;
        bool _over;
        bool _running;
        bool _isUpdated;
        float _lastUpdate;
        char _key;
};
