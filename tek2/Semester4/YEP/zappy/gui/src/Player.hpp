/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Player.hpp
*/

#pragma once

#include <string>
#include <iostream>

#include "raylib.h"

/**
 * @brief A class representing a player in the Zappy game.
 */
class Player
{
    public:
        Player(int id, int x, int y, int orientation, int level, const std::string& team)
            : id(id), x(x), y(y), orientation(orientation), level(level), team(team) {}

        ~Player() = default;

        int getId() const { return id; }
        int getX() const { return x; }
        int getY() const { return y; }
        int getOrientation() const { return orientation; }
        int getLevel() const { return level; }
        const std::string& getTeam() const { return team; }
        const int* getInventory() const { return inventory; }

        void setPosition(int newX, int newY) { x = newX; y = newY; }
        void setOrientation(int newOrientation) { orientation = newOrientation; }
        void setLevel(int newLevel) { level = newLevel; }
        void setInventory(int q0, int q1, int q2, int q3, int q4, int q5, int q6) {
            inventory[0] = q0;
            inventory[1] = q1;
            inventory[2] = q2;
            inventory[3] = q3;
            inventory[4] = q4;
            inventory[5] = q5;
            inventory[6] = q6;
        }

        void display(Model steve) const;
        // void expel();
        // void broadcast(const std::string& message);

    private:
        int id;
        int x;
        int y;
        int orientation;
        int level;
        std::string team;
        int inventory[7] = {0};
};