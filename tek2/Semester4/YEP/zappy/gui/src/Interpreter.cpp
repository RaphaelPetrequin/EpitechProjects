/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Interpreter.cpp
*/

#include "Interpreter.hpp"
#include "Player.hpp"
#include "Usage.hpp"

#include <iostream>
#include <vector>
#include <unistd.h>

/**
 * @brief Constructs an Interpreter with a reference to the GameState class.
 *
 * @param mediator A pointer to the Mediator instance that this Interpreter will use.
 */
Interpreter::Interpreter(GameState* gameState)
    : gameState(gameState)
{
    handlers = {
        {"msz", [this](std::istringstream& iss){ handle_msz(iss); }},
        {"bct", [this](std::istringstream& iss){ handle_bct(iss); }},
        {"tna", [this](std::istringstream& iss){ handle_tna(iss); }},
        {"pnw", [this](std::istringstream& iss){ handle_pnw(iss); }},
        {"ppo", [this](std::istringstream& iss){ handle_ppo(iss); }},
        {"plv", [this](std::istringstream& iss){ handle_plv(iss); }},
        {"pin", [this](std::istringstream& iss){ handle_pin(iss); }},
        {"pex", [this](std::istringstream& iss){ handle_pex(iss); }},
        {"pbc", [this](std::istringstream& iss){ handle_pbc(iss); }},
        {"pic", [this](std::istringstream& iss){ handle_pic(iss); }},
        {"pie", [this](std::istringstream& iss){ handle_pie(iss); }},
        {"pfk", [this](std::istringstream& iss){ handle_pfk(iss); }},
        {"pdr", [this](std::istringstream& iss){ handle_pdr(iss); }},
        {"pgt", [this](std::istringstream& iss){ handle_pgt(iss); }},
        {"pdi", [this](std::istringstream& iss){ handle_pdi(iss); }},
        {"enw", [this](std::istringstream& iss){ handle_enw(iss); }},
        {"ebo", [this](std::istringstream& iss){ handle_ebo(iss); }},
        {"edi", [this](std::istringstream& iss){ handle_edi(iss); }},
        {"sgt", [this](std::istringstream& iss){ handle_sgt(iss); }},
        {"sst", [this](std::istringstream& iss){ handle_sst(iss); }},
        {"seg", [this](std::istringstream& iss){ handle_seg(iss); }},
        {"smg", [this](std::istringstream& iss){ handle_smg(iss); }},
        {"suc", [this](std::istringstream& iss){ handle_suc(iss); }},
        {"sbp", [this](std::istringstream& iss){ handle_sbp(iss); }},
        {"deg", [this](std::istringstream& iss){ handle_deg(iss); }},
    };
}

/**
 * @brief Parses a message and dispatches it to the appropriate handler.
 *
 * @param message The full message line from the server.
 */
void Interpreter::handle(const std::string& message)
{
    std::istringstream iss(message);
    std::string command;
    iss >> command;

    auto it = handlers.find(command);
    if (it != handlers.end())
    {
        it->second(iss);
    }
    else
    {
        std::cout << "[Unknown command] " << message << "\n";
    }
}

/**
 * @brief Handles the "msz" command from the server, which provides the map size.
 *
 * @param iss A stream containing the parameters: width (X) and height (Y) of the map.
 */
void Interpreter::handle_msz(std::istringstream& iss)
{
    int x, y;
    iss >> x >> y;
    gameState->setSize(x, y);
}

/**
 * @brief Handles the "bct" command from the server, which provides resource quantities on a specific tile.
 *
 * @param iss A stream containing the tile coordinates (X, Y) followed by quantities of resources q0 to q6.
 */
void Interpreter::handle_bct(std::istringstream& iss)
{
    int x, y, q0, q1, q2, q3, q4, q5, q6;
    iss >> x >> y >> q0 >> q1 >> q2 >> q3 >> q4 >> q5 >> q6;
    gameState->updateTileResources(x, y, q0, q1, q2, q3, q4, q5, q6);
}

/**
 * @brief Handles the "tna" command which lists a team name.
 *
 * @param iss A stream containing the team name.
 */
void Interpreter::handle_tna(std::istringstream& iss)
{
    std::string teamName;
    std::getline(iss >> std::ws, teamName);
    gameState->addTeamName(teamName);
}

/**
 * @brief Handles the "pnw" command from the server, which indicates that a new player has connected.
 *
 * @param iss A stream containing the player's ID, position (X, Y), orientation, level, and team name.
 */
void Interpreter::handle_pnw(std::istringstream& iss)
{
    std::string idStr;
    int x, y, orientation, level, id;
    std::string team;
    iss >> idStr >> x >> y >> orientation >> level >> team;
    id = parseID(idStr);
    Player player{id, x, y, orientation, level, team};
    gameState->addPlayer(player);
}

/**
 * @brief Handles the "ppo" command which updates a player's position.
 *
 * @param iss A stream containing the player ID, X/Y position, and orientation.
 */
void Interpreter::handle_ppo(std::istringstream& iss)
{
    std::string idStr;
    int x, y, orientation; int id = 0;
    iss >> idStr >> x >> y >> orientation;
    id = parseID(idStr);
    gameState->updatePlayerPosition(id, x, y, orientation);
}

/**
 * @brief Handles the "plv" command which updates a player's level.
 *
 * @param iss A stream containing the player ID and their current level.
 */
void Interpreter::handle_plv(std::istringstream& iss)
{
    std::string idStr;
    int id, level;
    iss >> idStr >> level;
    id = parseID(idStr);
    gameState->updatePlayerLevel(id, level);
}

/**
 * @brief Handles the "pin" command which updates a player's inventory and position.
 *
 * @param iss A stream containing player ID, position, and inventory resource counts.
 */
void Interpreter::handle_pin(std::istringstream& iss)
{
    std::string idStr;
    int x, y; int q0, q1, q2, q3, q4, q5, q6; int id = 0;
    iss >> idStr >> x >> y >> q0 >> q1 >> q2 >> q3 >> q4 >> q5 >> q6;
    id = parseID(idStr);
    gameState->updatePlayerInventory(id, x, y, q0, q1, q2, q3, q4, q5, q6);
}

/**
 * @brief Handles the "pex" command which indicates a player has expelled others from their tile.
 *
 * @param iss A stream containing the ID of the player who performed the expulsion.
 */
void Interpreter::handle_pex(std::istringstream& iss)
{
    std::string idStr;
    int id;
    iss >> idStr;
    id = parseID(idStr);
    gameState->playerExpulsion(id);
}

/**
 * @brief Handles the "pbc" command which represents a broadcast message from a player.
 *
 * @param iss A stream containing the player ID and the broadcast message.
 */
void Interpreter::handle_pbc(std::istringstream& iss)
{
    std::string idStr;
    int id;
    iss >> idStr;
    id = parseID(idStr);
    std::string message;
    std::getline(iss >> std::ws, message);
    gameState->playerBroadcast(id, message);
}

/**
 * @brief Handles the "pic" command which signals the start of an incantation at a tile.
 *
 * @param iss A stream containing the position, level, and player IDs involved in the incantation.
 */
void Interpreter::handle_pic(std::istringstream& iss)
{
    int x, y, level;
    iss >> x >> y >> level;

    std::vector<int> players;
    std::string idStr;
    int playerId;

    while (iss >> idStr)
    {
        playerId = parseID(idStr);
        players.push_back(playerId);
    }

    gameState->incantationStart(x, y, level, players);
}

/**
 * @brief Handles the "pie" command which signals the end of an incantation at a tile.
 *
 * @param iss A stream containing the position and the result of the incantation.
 */
void Interpreter::handle_pie(std::istringstream& iss)
{
    int x, y, result;
    iss >> x >> y >> result;
    gameState->incantationEnd(x, y, result == 1);
}

/**
 * @brief Handles the "pfk" command which indicates that a player has laid an egg.
 *
 * @param iss A stream containing the player ID who laid the egg.
 */
void Interpreter::handle_pfk(std::istringstream& iss)
{
    std::string idStr;
    int playerId;
    iss >> idStr;
    playerId = parseID(idStr);
    gameState->playerLaidEgg(playerId);
}

/**
 * @brief Handles the "pdr" command which indicates that a player has dropped a resource.
 *
 * @param iss A stream containing the player ID and the resource number dropped.
 */
void Interpreter::handle_pdr(std::istringstream& iss)
{
    std::string idStr;
    int playerId, resource;
    iss >> idStr >> resource;
    playerId = parseID(idStr);
    gameState->playerDroppedResource(playerId, resource);
}

/**
 * @brief Handles the "pgt" command which indicates that a player has collected a resource.
 *
 * @param iss A stream containing the player ID and the resource number collected.
 */
void Interpreter::handle_pgt(std::istringstream& iss)
{
    std::string idStr;
    int playerId, resource;
    iss >> idStr >> resource;
    playerId = parseID(idStr);
    gameState->playerCollectedResource(playerId, resource);
}

/**
 * @brief Handles the "pdi" command which signals the death of a player.
 *
 * @param iss A stream containing the ID of the dead player.
 */
void Interpreter::handle_pdi(std::istringstream& iss)
{
    std::string idStr;
    int playerId;
    iss >> idStr;
    playerId = parseID(idStr);
    gameState->playerDied(playerId);
}

/**
 * @brief Handles the "enw" command which notifies that an egg has been laid by a player.
 *
 * @param iss A stream containing the egg number, player ID, and position.
 */
void Interpreter::handle_enw(std::istringstream& iss)
{
    std::string idStr;
    int eggNum = 0, playerId = 0, x = 0, y = 0;
    iss >> eggNum >> idStr >> x >> y;
    playerId = parseID(idStr);
    gameState->eggLaid(eggNum, playerId, x, y);
}

/**
 * @brief Handles the "ebo" command indicating a player connected for an egg.
 *
 * @param iss A stream containing the egg number.
 */
void Interpreter::handle_ebo(std::istringstream& iss)
{
    int eggNum;
    iss >> eggNum;
    gameState->eggPlayerConnection(eggNum);
}

/**
 * @brief Handles the "edi" command which signals the death of an egg.
 *
 * @param iss A stream containing the egg number.
 */
void Interpreter::handle_edi(std::istringstream& iss)
{
    int eggNum;
    iss >> eggNum;
    gameState->eggDied(eggNum);
}

/**
 * @brief Handles the "sgt" command which reports the current time unit.
 *
 * @param iss A stream containing the time unit value.
 */
void Interpreter::handle_sgt(std::istringstream& iss)
{
    int timeUnit;
    iss >> timeUnit;
    gameState->setTimeUnit(timeUnit);
}

/**
 * @brief Handles the "sst" command which confirms the modification of the time unit.
 *
 * @param iss A stream containing the new time unit value.
 */
void Interpreter::handle_sst(std::istringstream& iss)
{
    int newTimeUnit;
    iss >> newTimeUnit;
    gameState->setTimeUnitModified(newTimeUnit);
}

/**
 * @brief Handles the "seg" command which signals the end of the game with the winning team name.
 *
 * @param iss A stream containing the winning team's name.
 */
void Interpreter::handle_seg(std::istringstream& iss)
{
    std::string teamName;
    std::getline(iss >> std::ws, teamName);
    gameState->setWinningTeam(teamName);
}

/**
 * @brief Handles the "smg" command which carries a message from the server.
 *
 * @param iss A stream containing the message.
 */
void Interpreter::handle_smg(std::istringstream& iss)
{
    std::string message;
    std::getline(iss >> std::ws, message);
    gameState->addServerMessage(message);
}

/**
 * @brief Handles the "deg" command which is currently a placeholder for future implementation.
 */
void Interpreter::handle_deg(std::istringstream& iss)
{
    int showEggs = 0;
    iss >> showEggs;
    gameState->showEggs = (showEggs == 1);
}

/**
 * @brief Handles the "suc" command which indicates an unknown or incorrect command.
 */
void Interpreter::handle_suc(std::istringstream&)
{
    std::cout << "[Unknown Command Received]\n";
}

/**
 * @brief Handles the "sbp" command which indicates a command parameter issue.
 */
void Interpreter::handle_sbp(std::istringstream&)
{
    std::cout << "[Command Parameter Error]\n";
}