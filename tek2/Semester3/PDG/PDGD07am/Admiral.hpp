/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** Admiral.hpp
*/

#pragma once

#include <string>
#include "Federation.hpp"
#include "Borg.hpp"

namespace Federation {
    namespace Starfleet {

        class Admiral {
        private:
            std::string _name;

        public:
            bool (Ship::*movePtr)(Destination);
            void (Ship::*firePtr)(Borg::Ship *);

            Admiral(const std::string &name);

            void fire(Ship *ship, Borg::Ship *target);
            bool move(Ship *ship, Destination dest);
        };

    }
}
