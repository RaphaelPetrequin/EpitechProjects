/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** Carrier.cpp
*/

#include "Carrier.hpp"
#include <algorithm>
#include <cmath>

Carrier::Carrier(const std::string& id)
    : _id(id), _energy(300), _attack(100), _toughness(90), _speed(0)
{
    for (size_t i = 0; i < 5; ++i)
    {
        _droids[i] = nullptr;
    }
}

Carrier::~Carrier()
{
    for (size_t i = 0; i < 5; ++i)
    {
        delete _droids[i];
    }
}

size_t Carrier::getEnergy() const
{
    return _energy;
}

size_t Carrier::getSpeed() const
{
    return _speed;
}

const std::string& Carrier::getId() const
{
    return _id;
}

Carrier& Carrier::operator<<(Droid*& droid)
{
    for (size_t i = 0; i < 5; ++i)
    {
        if (_droids[i] == nullptr)
        {
            _droids[i] = droid;
            droid = nullptr;
            recalculateSpeed();
            break;
        }
    }
    return *this;
}

Carrier& Carrier::operator>>(Droid*& droid)
{
    for (size_t i = 0; i < 5; ++i)
    {
        if (_droids[i] != nullptr)
        {
            droid = _droids[i];
            _droids[i] = nullptr;
            recalculateSpeed();
            break;
        }
    }
    return *this;
}

Droid*& Carrier::operator[](size_t index)
{
    return _droids[index];
}

const Droid* Carrier::operator[](size_t index) const
{
    return _droids[index];
}

Carrier& Carrier::operator~()
{
    recalculateSpeed();
    return *this;
}

bool Carrier::operator()(int x, int y)
{
    if (_speed == 0)
    {
        return false;
    }

    size_t cost = (std::abs(x) + std::abs(y)) * (10 + std::count_if(_droids, _droids + 5, [](Droid* d) { return d != nullptr; }));
    if (_energy < cost)
    {
        return false;
    }

    _energy -= cost;
    return true;
}

Carrier& Carrier::operator<<(size_t& energy)
{
    size_t maxEnergy = 600;
    size_t toCharge = std::min(maxEnergy - _energy, energy);
    _energy += toCharge;
    energy -= toCharge;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Carrier& carrier)
{
    os << "Carrier '" << carrier.getId() << "' Droid(s) on-board:\n";
    for (size_t i = 0; i < 5; ++i) {
        os << "[" << i << "] : ";
        const Droid* droid = carrier[i];
        if (droid != nullptr)
        {
            os << *droid << "\n";
        }
        else
        {
            os << "Free\n";
        }
    }
    os << "Speed : " << carrier.getSpeed() << ", Energy " << carrier.getEnergy();
    return os;
}


void Carrier::recalculateSpeed()
{
    size_t droidCount = std::count_if(_droids, _droids + 5, [](Droid* d) { return d != nullptr; });
    _speed = (droidCount > 0) ? 100 - (10 * droidCount) : 0;
}
