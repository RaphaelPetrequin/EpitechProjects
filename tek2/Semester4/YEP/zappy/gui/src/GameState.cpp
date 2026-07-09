/*
** EPITECH PROJECT, 2024
** gui
** File description:
** GameState.cpp
*/

#include "GameState.hpp"

#include <algorithm>

/**
 * @brief Adds a player to the game state.
 */
void GameState::addPlayer(const Player& player)
{
    std::lock_guard<std::mutex> lock(mtx);
    players.push_back(player);
    logQueue.push("Player " + std::to_string(player.getId()) + " joined team " + player.getTeam() + ".");
}

/**
 * @brief Sets the size of the game map and initializes the tiles.
 *
 * This function creates a grid of tiles based on the specified width and height.
 * Each tile is initialized with its coordinates.
 *
 * @param mapWidth The width of the game map.
 * @param mapHeight The height of the game map.
 */
void GameState::setSize(int mapWidth, int mapHeight)
{
    std::lock_guard<std::mutex> lock(mtx);

    for (int x = 0; x < mapWidth; ++x)
    {
        for (int y = 0; y < mapHeight; ++y)
        {
            tiles.emplace_back(x, y);
        }
    }

    width = mapWidth;
    height = mapHeight;
    logQueue.push("Game map size set to " + std::to_string(mapWidth) + "x" + std::to_string(mapHeight) + ".");
}

/**
 * @brief Updates the resources of a tile at the specified coordinates.
 *
 * @param x The X coordinate of the tile.
 * @param y The Y coordinate of the tile.
 * @param q0 Quantity of resource 0 (pig -> food).
 * @param q1 Quantity of resource 1 (coal -> linemate).
 * @param q2 Quantity of resource 2 (iron -> deraumere).
 * @param q3 Quantity of resource 3 (redstone -> sibur).
 * @param q4 Quantity of resource 4 (lapis -> mendiane).
 * @param q5 Quantity of resource 5 (emerald -> phiras).
 * @param q6 Quantity of resource 6 (diamond -> thystame).
 */
void GameState::updateTileResources(int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6)
{
    std::lock_guard<std::mutex> lock(mtx);
    for (Tile& tile : tiles)
    {
        if (tile.getX() == x && tile.getY() == y)
        {
            tile.updateResources(q0, q1, q2, q3, q4, q5, q6);
            return;
        }
    }
    logQueue.push("Tile (" + std::to_string(x) + ", " + std::to_string(y) + ") updated with resources.");
}

/**
 * @brief Adds a team name to the game state.
 *
 * @param teamName The name of the team to be added.
 */
void GameState::addTeamName(const std::string& teamName)
{
    std::lock_guard<std::mutex> lock(mtx);
    teamNames.push_back(teamName);
    logQueue.push("Team " + teamName + " has been added to the game.");
}

/**
 * @brief Updates the position and orientation of a player.
 *
 * @param id The ID of the player to update.
 * @param x The new X coordinate of the player.
 * @param y The new Y coordinate of the player.
 * @param orientation The new orientation of the player.
 */
void GameState::updatePlayerPosition(int id, int x, int y, int orientation)
{
    static std::vector<std::string> orientations = { "NORTH", "EAST", "SOUTH", "WEST" };
    std::lock_guard<std::mutex> lock(mtx);
    for (Player& player : players)
    {
        if (player.getId() == id)
        {
            player.setPosition(x, y);
            player.setOrientation(orientation);
            return;
        }
    }
    logQueue.push("Player " + std::to_string(id) + " move to (" + std::to_string(x) + ", " + std::to_string(y) + ") looking " + orientations[orientation] + ".");
}

/**
 * @brief Updates the level of a player.
 *
 * @param id The ID of the player whose level is to be updated.
 * @param level The new level of the player.
 */
void GameState::updatePlayerLevel(int id, int level)
{
    std::lock_guard<std::mutex> lock(mtx);
    for (Player& player : players)
    {
        if (player.getId() == id)
        {
            player.setLevel(level);
            return;
        }
    }
    logQueue.push("Player " + std::to_string(id) + " level updated to " + std::to_string(level) + ".");
}

/**
 * @brief Updates the inventory of a player, including their position.
 *
 * @param id The ID of the player whose inventory is to be updated.
 * @param x The new X coordinate of the player.
 * @param y The new Y coordinate of the player.
 * @param q0 Quantity of resource 0 (pig -> food).
 * @param q1 Quantity of resource 1 (coal -> linemate).
 * @param q2 Quantity of resource 2 (iron -> deraumere).
 * @param q3 Quantity of resource 3 (redstone -> sibur).
 * @param q4 Quantity of resource 4 (lapis -> mendiane).
 * @param q5 Quantity of resource 5 (emerald -> phiras).
 * @param q6 Quantity of resource 6 (diamond -> thystame).
 */
void GameState::updatePlayerInventory(int id, int x, int y, int q0, int q1, int q2, int q3, int q4, int q5, int q6)
{
    std::lock_guard<std::mutex> lock(mtx);
    for (Player& player : players)
    {
        if (player.getId() == id)
        {
            player.setPosition(x, y);
            int newQuantities[7] = {q0, q1, q2, q3, q4, q5, q6};
            if (player.getInventory()[0] > q0)
            {
                isMining = false;
            }
            for (int index = 1; index < 7; index++)
            {
                if (player.getInventory()[index] < newQuantities[index])
                {
                   isMining = true;
                   break;
                }
            }
            player.setInventory(q0, q1, q2, q3, q4, q5, q6);
            return;
        }
    }
    logQueue.push("Player " + std::to_string(id) + " inventory updated at (" + std::to_string(x) + ", " + std::to_string(y) + ") with resources: " + std::to_string(q0) + ", " + std::to_string(q1) + ", " + std::to_string(q2) + ", " + std::to_string(q3) + ", " + std::to_string(q4) + ", " + std::to_string(q5) + ", " + std::to_string(q6) + ".");
}

/**
 * @brief Handles the expulsion of a player from their tile.
 *
 * @param id The ID of the player who is expelling others.
 */
void GameState::playerExpulsion(int id)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Player " + std::to_string(id) + " has expelled other players from their tile.");
}

/**
 * @brief Broadcasts a message from a player to all players.
 *
 * @param id The ID of the player sending the message.
 * @param message The message to be broadcasted.
 */
void GameState::playerBroadcast(int id, const std::string& message)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Player " + std::to_string(id) + " broadcasts: " + message);

    // Find the player with the given id
    auto it = std::find_if(players.begin(), players.end(),
        [id](const Player& p) { return p.getId() == id; });
    if (it != players.end())
    {
        // Push the player's coordinates to the animation queue
        broadcastAnimation.push({it->getX(), it->getY()});
    }
}

/**
 * @brief Starts an incantation at a specified tile.
 *
 * @param x The X coordinate of the tile where the incantation starts.
 * @param y The Y coordinate of the tile where the incantation starts.
 * @param level The level of the incantation.
 * @param playerIds A vector containing the IDs of players participating in the incantation.
 */
void GameState::incantationStart(int x, int y, int level, const std::vector<int>& playerIds)
{
    std::lock_guard<std::mutex> lock(mtx);
    std::string logMessage;
    logMessage = "Incantation started at (" + std::to_string(x) + ", " + std::to_string(y) + ") at level " + std::to_string(level) + ":";
    for (int playerId : playerIds)
    {
        logMessage += "\nPlayer " + std::to_string(playerId) + " is participating in the incantation.";
        auto it = std::find_if(players.begin(), players.end(),
        [playerId](const Player& p) { return p.getId() == playerId; });
        if (it != players.end())
        {
            // Push the animation request (convert to world coords if needed)
            incantationAnimationsStart.push({it->getX(), it->getY()});
        }
    }
    logQueue.push(logMessage);
}

/**
 * @brief Ends an incantation at a specified tile.
 *
 * @param x The X coordinate of the tile where the incantation ends.
 * @param y The Y coordinate of the tile where the incantation ends.
 * @param success Indicates whether the incantation was successful.
 */
void GameState::incantationEnd(int x, int y, bool success)
{
    std::lock_guard<std::mutex> lock(mtx);
    if (success)
    {
        logQueue.push("Incantation at (" + std::to_string(x) + ", " + std::to_string(y) + ") was successful.");
        incantationAnimationsEnd.push({x, y});
    }
    else
    {
        logQueue.push("Incantation at (" + std::to_string(x) + ", " + std::to_string(y) + ") failed.");
    }
}

/**
 * @brief Handles the event when a player lays an egg.
 *
 * @param playerId The ID of the player who laid the egg.
 */
void GameState::playerLaidEgg(int playerId)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Player " + std::to_string(playerId) + " laid an egg.");

}

/**
 * @brief Handles the event when a player drops a resource.
 *
 * @param playerId The ID of the player who dropped the resource.
 * @param resource The type of resource dropped.
 */
void GameState::playerDroppedResource(int playerId, int resource)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Player " + std::to_string(playerId) + " dropped resource " + std::to_string(resource) + ".");
}

/**
 * @brief Handles the event when a player collects a resource.
 *
 * @param playerId The ID of the player who collected the resource.
 * @param resource The type of resource collected.
 */
void GameState::playerCollectedResource(int playerId, int resource)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Player " + std::to_string(playerId) + " collected resource " + std::to_string(resource) + ".");
}

/**
 * @brief Removes a player from the game state when they die.
 *
 * @param playerId The ID of the player who has died.
 */
void GameState::playerDied(int playerId)
{
    std::lock_guard<std::mutex> lock(mtx);
    players.erase(
        std::remove_if(players.begin(), players.end(),
            [playerId](const Player& p) { return p.getId() == playerId; }),
        players.end()
    );
    logQueue.push("Player " + std::to_string(playerId) + " starved to death.");
}

/**
 * @brief Handles the event when an egg is laid by a player.
 *
 * @param eggNum The number of the egg.
 * @param playerId The ID of the player who laid the egg.
 * @param x The X coordinate where the egg was laid.
 * @param y The Y coordinate where the egg was laid.
 */
void GameState::eggLaid(int eggNum, int playerId, int x, int y)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Egg " + std::to_string(eggNum) + " laid by player " + std::to_string(playerId) + " at (" + std::to_string(x) + ", " + std::to_string(y) + ").");
    eggs.emplace_back(eggNum, playerId, x, y);
}

/**
 * @brief Handles the event when a player connects to an egg.
 *
 * @param eggNum The number of the egg.
 */
void GameState::eggPlayerConnection(int eggNum)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Player connected to egg " + std::to_string(eggNum) + ".");
}

/**
 * @brief Handles the event when an egg dies.
 *
 * @param eggNum The number of the egg that died.
 */
void GameState::eggDied(int eggNum)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Egg " + std::to_string(eggNum) + " has died.");
    eggs.erase(std::remove_if(eggs.begin(), eggs.end(), [eggNum](const Egg& egg) { return egg.getId() == eggNum; }), eggs.end());
}

/**
 * @brief Sets the current time unit of the game.
 *
 * @param timeUnit The current time unit.
 */
void GameState::setTimeUnit(int timeUnitValue)
{
    std::lock_guard<std::mutex> lock(mtx);
    timeUnit = timeUnitValue;
    logQueue.push("Time unit set to " + std::to_string(timeUnitValue) + ".");
}

/**
 * @brief Sets the modified time unit of the game.
 *
 * @param newTimeUnit The new time unit to be set.
 */
void GameState::setTimeUnitModified(int newTimeUnit)
{
    std::lock_guard<std::mutex> lock(mtx);
    timeUnit = newTimeUnit;
    logQueue.push("Time unit modified to " + std::to_string(newTimeUnit) + ".");
}

/**
 * @brief Sets the winning team of the game.
 *
 * @param teamName The name of the winning team.
 */
void GameState::setWinningTeam(const std::string& teamName)
{
    std::lock_guard<std::mutex> lock(mtx);
    teamWinner = teamName;
    logQueue.push( "The team " + teamName + " won the game.");
}

/**
 * @brief Adds a server message to the game state.
 *
 * This function is currently a placeholder and does not implement any logic.
 *
 * @param message The server message to be added.
 */
void GameState::addServerMessage(const std::string& message)
{
    std::lock_guard<std::mutex> lock(mtx);
    logQueue.push("Server message: " + message);
}

/**
 * @brief Pushes a log message to the log queue.
 *
 * @param log The log message to be pushed.
 */
void GameState::pushLog(const std::string& log)
{
    logQueue.push(log);
}

/**
 * @brief Pops a log message from the log queue.
 *
 * @return An optional containing the log message if available, or std::nullopt if the queue is empty.
 */
std::optional<std::string> GameState::popLog()
{
    return logQueue.pop();
}