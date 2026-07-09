/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** Droid.cpp
*/

#include "Droid.hpp"
#include <algorithm>

Droid::Droid(std::string serial)
    : _id(serial), _energy(50), _attack(25), _toughness(15)
{
    this->_status = new std::string("Standing by");
    this->speak("Activated");
}

Droid::Droid(Droid const &other)
    : _id(other._id), _energy(other._energy),
      _attack(other._attack), _toughness(other._toughness), _memory(other._memory)
{
    if (other._status) {
        this->_status = new std::string(*(other._status));
    } else {
        this->_status = new std::string("Standing by");
    }
    this->speak("Activated, Memory Dumped");
}

Droid::~Droid()
{
    if (this->_status) {
        delete this->_status;
    }
    std::cout << "Droid '" << _id << "' Destroyed" << std::endl;
}

Droid& Droid::operator=(const Droid &other)
{
    if (this != &other) {
        _id = other._id;
        _energy = other._energy;
        _status = other._status;
    }
    return *this;
}

bool Droid::operator==(const Droid &other) const { return (*(this->_status) == *(other._status)); }

bool Droid::operator!=(const Droid &other) const { return !(*this == other); }

Droid& Droid::operator<<(size_t& energy)
{
    const size_t maxEnergyLevel = 100;

    if (_energy < maxEnergyLevel) {
        size_t energyNeeded = std::min(maxEnergyLevel - _energy, energy);
        _energy += energyNeeded;
        energy -= energyNeeded;
    }
    return *this;
}

std::string Droid::getId() const { return _id; }

size_t Droid::getEnergy() const { return _energy; }

size_t Droid::getAttack() const { return _attack; }

size_t Droid::getToughness() const { return _toughness; }

std::string *Droid::getStatus() const { return this->_status; }

DroidMemory* Droid::getBattleData() const { return _battleData; }

void Droid::setId(const std::string &serial) { _id = serial; }

void Droid::setEnergy(size_t energy)
{
    const size_t maxEnergyLevel = 100;
    _energy = std::min(energy, maxEnergyLevel);
}

void Droid::setStatus(std::string *status)
{
    if (status != nullptr) {
        this->_status = status;
    }
}

void Droid::setBattleData(DroidMemory* memory)
{
    if (_battleData) {
        delete _battleData;
    }
    _battleData = memory ? new DroidMemory(*memory) : nullptr;
}

void Droid::speak(const std::string& message) const { std::cout << "Droid '" << _id << "' " << message << std::endl; }

void Droid::display() const { std::cout << "Droid '" << _id << "', " << _status << ", " << _energy << std::endl; }

std::ostream& operator<<(std::ostream& os, const Droid& droid)
{
    size_t energyMax = 100;
    if (droid.getEnergy() > energyMax) {
        os << "Droid '" << droid.getId() << "', " << *(droid.getStatus()) << ", " << 100;
    } else {
       os << "Droid '" << droid.getId() << "', " << *(droid.getStatus()) << ", " << droid.getEnergy();
    }
    return os;
}
