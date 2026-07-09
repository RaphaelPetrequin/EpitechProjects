/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** Federation.cpp
*/

#include "Federation.hpp"
#include "Borg.hpp"

namespace Federation
{
    namespace Starfleet
    {
        Captain::Captain(std::string name) : _name(name), _age(0) {}

        Captain::~Captain() {}

        std::string Captain::getName()
        {
            return _name;
        }

        int Captain::getAge()
        {
            return _age;
        }

        void Captain::setAge(int age)
        {
            _age = age;
        }

        Ship::Ship(int length, int width, const std::string& name, short maxWarp, int photonTorpedo)
            : _length(length), _width(width), _name(name), _maxWarp(maxWarp), _location(EARTH), _home(EARTH), _shield(100), _photonTorpedo(photonTorpedo)
        {
            std::cout << "The ship USS " << _name << " has been finished." << std::endl;
            std::cout << "It is " << _length << " m in length and " << _width << " m in width." << std::endl;
            std::cout << "It can go to Warp " << _maxWarp << "!" << std::endl;

            if (_photonTorpedo > 0) {
                std::cout << "Weapons are set: " << _photonTorpedo << " torpedoes ready." << std::endl;
            }
        }

        Ship::~Ship() {}

        void Ship::setupCore(WarpSystem::Core* core)
        {
            _core = core;
            std::cout << "USS " << _name << ": The core is set." << std::endl;
        }

        void Ship::checkCore()
        {
            if (_core && _core->checkReactor()) {
                bool stability = _core->checkReactor()->isStable();
                std::cout << "USS " << _name << ": The core is "
                          << (stability ? "stable" : "unstable") << " at the time." << std::endl;
            } else {
                std::cout << "USS " << _name << ": No core is set." << std::endl;
            }
        }

        WarpSystem::Core * Ship::getCore()
        {
            return _core;
        }

        void Ship::promote(Captain* captain)
        {
            _captain = captain;
            std::cout << _captain->getName() << ": I'm glad to be the captain of the USS " << _name << "." << std::endl;
        }

        bool Ship::move(int warp, Destination d)
        {
            if (warp <= _maxWarp && d != _location && _core->checkReactor()->isStable())
            {
                _location = d;
                return true;
            }
            return false;
        }

        bool Ship::move(int warp)
        {
            return move(warp, _home);
        }

        bool Ship::move(Destination d)
        {
            return move(_maxWarp, d);
        }

        bool Ship::move()
        {
            return move(_maxWarp, _home);
        }

        int Ship::getShield()
        {
            return _shield;
        }

        void Ship::setShield(int shield)
        {
            _shield = shield;
        }

        int Ship::getTorpedo()
        {
            return _photonTorpedo;
        }

        void Ship::setTorpedo(int torpedo)
        {
            _photonTorpedo = torpedo;
        }

        void Ship::fire(Borg::Ship* target)
        {
            if (_photonTorpedo > 0) {
                _photonTorpedo--;
                std::cout << _name << ": Firing on target. " << _photonTorpedo << " torpedoes remaining." << std::endl;
                target->setShield((target->getShield() - 50));
            } else {
                std::cout << _name << ": No more torpedo to fire, " << (_captain ? _captain->getName() : "Captain") << "!" << std::endl;
            }
        }

        void Ship::fire(int torpedoes, Borg::Ship* target)
        {
            if (_photonTorpedo >= torpedoes) {
                _photonTorpedo -= torpedoes;
                std::cout << _name << ": Firing on target. " << _photonTorpedo << " torpedoes remaining." << std::endl;
                target->setShield(((target->getShield() - 50) * torpedoes));
            } else {
                std::cout << _name << ": Not enough torpedoes to fire, " << (_captain ? _captain->getName() : "Captain") << "!" << std::endl;
            }
        }
    }

    Ship::Ship(int length, int width, std::string name)
        : _length(length), _width(width), _name(name), _maxWarp(1), _core(nullptr), _location(VULCAN), _home(VULCAN)
    {
        std::cout << "The independent ship " << _name << " just finished its construction." << std::endl;
        std::cout << "It is " << _length << " m in length and " << _width << " m in width." << std::endl;
    }

    Ship::~Ship() {}

    void Ship::setupCore(WarpSystem::Core* core)
    {
        _core = core;
        std::cout << _name << ": The core is set." << std::endl;
    }

    void Ship::checkCore()
    {
        if (_core && _core->checkReactor()) {
            bool stability = _core->checkReactor()->isStable();
            std::cout << _name << ": The core is "
                      << (stability ? "stable" : "unstable") << " at the time." << std::endl;
        }
    }

    WarpSystem::Core *Federation::Ship::getCore()
    {
        return _core;
    }

    bool Ship::move(int warp, Destination d)
    {
        if (warp <= _maxWarp && d != _location && _core->checkReactor()->isStable())
        {
            _location = d;
            return true;
        }
        return false;
    }

    bool Ship::move(int warp)
    {
        return move(warp, _home);
    }

    bool Ship::move(Destination d)
    {
        return move(_maxWarp, d);
    }

    bool Ship::move()
    {
        return move(_maxWarp, _home);
    }
}
