/*
** EPITECH PROJECT, 2024
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** BorgQueen.cpp
*/

#include "BorgQueen.hpp"
#include <iostream>

namespace Borg {

    BorgQueen::BorgQueen()
    {
        movePtr = &Ship::move;
        firePtr = &Ship::fire;
        destroyPtr = &Ship::fire;
    }

    bool BorgQueen::move(Ship *ship, Destination dest)
    {
        return (ship->*movePtr)(dest);
    }

    void BorgQueen::fire(Ship *ship, Federation::Starfleet::Ship *target)
    {
        (ship->*firePtr)(target);
    }

    void BorgQueen::destroy(Ship *ship, Federation::Ship *target)
    {
        (ship->*destroyPtr)(target);
    }
}
