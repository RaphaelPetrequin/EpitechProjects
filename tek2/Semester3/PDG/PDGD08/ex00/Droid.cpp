/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** Droid.cpp
*/

#include "Droid.hpp"

Droid::Droid(std::string serial)
    : _id(serial), _energy(50), _attack(25), _toughness(15)
{
    this->_status = new std::string("Standing by");
    this->speak("Activated");
}

Droid::Droid(Droid const &other)
    : _id(other._id), _energy(other._energy), _attack(other._attack), _toughness(other._toughness)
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
    this->speak("Destroyed");
}

std::string Droid::getId() const { return _id; }

size_t Droid::getEnergy() const { return _energy; }

size_t Droid::getAttack() const { return _attack; }

size_t Droid::getToughness() const { return _toughness; }

std::string *Droid::getStatus() const { return this->_status; }

void Droid::setId(const std::string &id) { this->_id = id; }

void Droid::setEnergy(size_t energy) { this->_energy = energy; }

void Droid::setStatus(std::string *status) {
    delete this->_status;
    this->_status = new std::string(*status);
}

void Droid::speak(const std::string& message) const {
    std::cout << "Droid '" << _id << "' " << message << std::endl;
}

Droid& Droid::operator=(Droid const &other)
{
    this->_id = other._id;
    this->_energy = other._energy;
    delete this->_status;
    this->_status = new std::string(*(other._status));
    return *this;
}

bool Droid::operator==(const Droid &other) const
{
    return _id == other._id && _energy == other._energy && _attack == other._attack &&
           _toughness == other._toughness && *_status == *(other._status);
}

bool Droid::operator!=(const Droid &other) const
{
    return !(*this == other);
}

Droid& Droid::operator<<(size_t& energy)
{
    const int energyMax = 100;

    if (this->_energy < energyMax) {
        int take = std::min(energyMax - this->_energy, energy);
        this->_energy += take;
        energy -= take;
    }
    return(*this);
}

std::ostream& operator<<(std::ostream& os, const Droid& droid)
{
    size_t energyMax = 100;
    if (droid.getEnergy() > energyMax) {
        os << "Droid '" << droid.getId() << "', " << *(droid.getStatus()) << ", 100";
    } else {
        os << "Droid '" << droid.getId() << "', " << *(droid.getStatus()) << ", " << droid.getEnergy();
    }
    return os;
}
