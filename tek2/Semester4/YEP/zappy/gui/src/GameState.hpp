/*
** EPITECH PROJECT, 2024
** gui
** File description:
** GameState.hpp
*/

#pragma once

#include <vector>
#include <string>
#include <mutex>

#include "Player.hpp"
#include "Tile.hpp"
#include "Egg.hpp"
#include "SafeQueue.hpp"

/**
 * @brief A class representing the game state, including players and tiles.
 */
class GameState
{
    public:
        void addPlayer(const Player& player);
        void setSize(int width, int height);
        void updateTileResources(int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6);
        void addTeamName(const std::string& teamName);
        void updatePlayerPosition(int id, int x, int y, int orientation);
        void updatePlayerLevel(int id, int level);
        void updatePlayerInventory(int id, int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6);
        void playerExpulsion(int id);
        void playerBroadcast(int id, const std::string& message);
        void incantationStart(int x, int y, int level, const std::vector<int>& playerIds);
        void incantationEnd(int x, int y, bool success);
        void playerLaidEgg(int playerId);
        void playerDroppedResource(int playerId, int resource);
        void playerCollectedResource(int playerId, int resource);
        void playerDied(int playerId);
        void eggLaid(int eggNum, int playerId, int x, int y);
        void eggPlayerConnection(int eggNum);
        void eggDied(int eggNum);
        void setTimeUnit(int timeUnit);
        void setTimeUnitModified(int newTimeUnit);
        void setWinningTeam(const std::string& teamName);
        void addServerMessage(const std::string& message);
        void pushLog(const std::string& log);
        std::optional<std::string> popLog();

        int width;
        int height;
        int timeUnit;
        bool showEggs = false;
        std::vector<Player> players;
        std::vector<Tile> tiles;
        std::vector<Egg> eggs;
        std::mutex mtx;
        std::vector<std::string> teamNames;
        SafeQueue<std::string> logQueue;
        bool isMining = false;
        std::queue<std::pair<float, float>> incantationAnimationsStart;
        std::queue<std::pair<float, float>> incantationAnimationsEnd;
        std::queue<std::pair<float, float>> broadcastAnimation;
        std::string teamWinner;
};