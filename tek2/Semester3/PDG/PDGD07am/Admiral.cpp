/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** Admiral.cpp
*/

#include "Admiral.hpp"
#include <iostream>

namespace Federation {
    namespace Starfleet {

        Admiral::Admiral(const std::string &name) : _name(name)
        {
            std::cout << "Admiral " << _name << " ready for action." << std::endl;
            movePtr = &Ship::move;
            firePtr = &Ship::fire;
        }

        void Admiral::fire(Ship *ship, Borg::Ship *target)
        {
            std::cout << "On order from Admiral " << _name << ":" << std::endl;
            (ship->*firePtr)(target);
        }

        bool Admiral::move(Ship *ship, Destination dest)
        {
            return (ship->*movePtr)(dest);
        }

    }
}
