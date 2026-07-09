/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** Federation.hpp
*/

#pragma once

#include "WarpSystem.hpp"
#include "Destination.hpp"
// #include "Borg.hpp"
#include <string>
#include <iostream>

namespace Borg { class Ship; }

namespace Federation
{
    namespace Starfleet
    {
        class Captain
        {
            public:
                Captain(std::string name);
                ~Captain();
                std::string getName();
                int getAge();
                void setAge(int age);
            private:
                std::string _name;
                int _age ;
        };

        class Ship
        {
            public:
                Ship(int length = 289, int width = 132, const std::string& name = "Entreprise", short maxWarp = 6, int torpedoes = 0);
                ~Ship();
                void setupCore(WarpSystem::Core *core);
                void checkCore();
                WarpSystem::Core *getCore();
                void promote(Captain* captain);
                bool move(int warp, Destination d);
                bool move(int warp);
                bool move(Destination d);
                bool move();
                int getShield();
                void setShield(int shield);
                int getTorpedo();
                void setTorpedo(int torpedo);
                void fire(Borg::Ship *target);
                void fire(int torpedoes, Borg::Ship *target);
            private:
                int _length;
                int _width;
                std::string _name;
                short _maxWarp;
                WarpSystem::Core *_core;
                Captain *_captain;
                Destination _location;
                Destination _home;
                int _shield;
                int _photonTorpedo;
        };

        class Ensign
        {
            public:
                Ensign(std::string name)
                {
                    _name = name;
                    std::cout << "Ensign " << _name << ", awaiting orders." << std::endl;
                }

                Ensign() = delete;

                Ensign& operator=(const Ensign& other) = delete;

            private:
                std::string _name;
        };
    }

    class Ship {
        public:
            Ship(int length, int width, std::string name);
            ~Ship();
            void setupCore(WarpSystem::Core* core);
            void checkCore();
            WarpSystem::Core *getCore();
            bool move(int warp, Destination d);
            bool move(int warp);
            bool move(Destination d);
            bool move();

        private:
            int _length;
            int _width;
            std::string _name;
            short _maxWarp;
            WarpSystem::Core* _core;
            Destination _location;
            Destination _home;
    };
}
