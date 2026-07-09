/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** Borg.cpp
*/

#include "Borg.hpp"
#include "Federation.hpp"

namespace Borg {
    Ship::Ship(int weaponFrequency, short repair)
        : _side(300), _maxWarp(9), _core(nullptr), _shield(100), _weaponFrequency(weaponFrequency), _repair(repair)
    {
        std::cout << "We are the Borgs. Lower your shields and surrender yourselves unconditionally." << std::endl;
        std::cout << "Your biological characteristics and technologies will be assimilated." << std::endl;
        std::cout << "Resistance is futile." << std::endl;
    }

    Ship::~Ship() {}

    void Ship::setupCore(WarpSystem::Core* core)
    {
        _core = core;
    }

    void Ship::checkCore()
    {
        if (_core && _core->checkReactor()) {
            bool stability = _core->checkReactor()->isStable();
            std::cout << (stability ? "Everything is in order." : "Critical failure imminent.") << std::endl;
        }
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

    int Ship::getWeaponFrequency()
    {
        return _weaponFrequency;
    }

    void Ship::setWeaponFrequency(int frequency)
    {
        _weaponFrequency = frequency;
    }

    short Ship::getRepair()
    {
        return _repair;
    }

    void Ship::setRepair(short repair)
    {
        _repair = repair;
    }

    void Ship::fire(Federation::Starfleet::Ship *target)
    {
        if (target == nullptr)
            return;

        target->setShield(target->getShield() - _weaponFrequency);
        std::cout << "Firing on target with " << _weaponFrequency << "GW frequency.\n";
    }

    void Ship::fire(Federation::Ship *target)
    {
        if (target == nullptr || target->getCore() == nullptr)
            return;

        target->getCore()->checkReactor()->setStability(false);
        std::cout << "Firing on target with " << _weaponFrequency << "GW frequency.\n";
    }

    void Ship::repair()
    {
        if (_repair > 0)
        {
            _repair--;
            _shield = 100;
            std::cout << "Begin shield re-initialisation... Done. Awaiting further instructions.\n";
        }
        else
        {
            std::cout << "Energy cells depleted, shield weakening.\n";
        }
    }
}
