/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** BorgQueen.hpp
*/

#pragma once

#include "Borg.hpp"
#include "Federation.hpp"
#include <string>

namespace Borg
{
    class BorgQueen
    {
        public:
            bool (Ship::*movePtr)(Destination);
            void (Ship::*firePtr)(Federation::Starfleet::Ship *);
            void (Ship::*destroyPtr)(Federation::Ship *);

            BorgQueen();

            bool move(Ship *ship, Destination dest);
            void fire(Ship *ship, Federation::Starfleet::Ship *target);
            void destroy(Ship *ship, Federation::Ship *target);
    };
}
