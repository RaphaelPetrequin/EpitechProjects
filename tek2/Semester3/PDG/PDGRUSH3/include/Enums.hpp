/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** Enums.hpp
*/

#pragma once

enum Mode
{
    ERROR = 0,
    HELP = 1,
    NCURSES = 2,
    SFML = 3
};

enum Modules
{
    USER = 0,
    TIME = 1,
    OS = 2,
    CPU = 3,
    RAM = 4,
    BATTERY = 5,
    DISK = 6
};

enum Key
{
    UP = 0,
    DOWN = 1,
    RIGHT = 2,
    LEFT = 3,
    CLOSE = 4,
    DETAILS = 5
};