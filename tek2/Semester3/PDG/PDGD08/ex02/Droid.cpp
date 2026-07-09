/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** Droid.cpp
*/

#include "Droid.hpp"
#include <algorithm>

// __________Constructors__________ //
Droid::Droid(std::string serial)
    : _id(serial), _energy(50), _attack(25), _toughness(15)
{
    this->_status = std::string("Standing by");
    this->speak("Activated");
}
Droid::Droid(const Droid &other)
    : _id(other._id), _energy(other._energy), _attack(other._attack),
    _toughness(other._toughness), _status(other._status), _memory(other._memory)
{
    this->speak("Activated, Memory Dumped");
}
//////////////////////////////////////

// __________Destructor__________ //
Droid::~Droid() { std::cout << "Droid '" << _id << "' Destroyed" << std::endl; }

// __________Operators__________ //
Droid& Droid::operator=(const Droid &other)
{
    if (this != &other) {  // Prevent self-assignment
        _id = other._id;
        _energy = other._energy;
        _status = other._status;
        _memory = other._memory;
    }
    return *this;
}
bool Droid::operator==(const Droid &other) const { return _status == other._status; }
bool Droid::operator!=(const Droid &other) const { return !(*this == other); }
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
///////////////////////////////////

// __________Get Fcts__________ //
std::string Droid::getId() const { return _id; }
size_t Droid::getEnergy() const { return _energy; }
size_t Droid::getAttack() const { return _attack; }
size_t Droid::getToughness() const { return _toughness; }
std::string Droid::getStatus() const { return _status; }
const DroidMemory& Droid::getMemory() const { return _memory; }
//////////////////////////////////

// __________Set Fcts__________ //
void Droid::setId(const std::string &id) { this->_id = id; }
void Droid::setEnergy(size_t energy) { this->_energy = energy; }
void Droid::setStatus(std::string *status) { this->_status = *status; }
//////////////////////////////////

// __________Public Print Method__________ //
void Droid::speak(const std::string& message) const { std::cout << "Droid '" << _id << "' " << message << std::endl; }
void Droid::print() const { std::cout << "Droid '" << _id << "', " << _status << ", " << _energy << std::endl; }
/////////////////////////////////////////////

// Overloaded operator() to assign tasks to the Droid
bool Droid::operator()(const std::string* task, size_t exp)
{
    // Check if there's enough energy to perform the task
    const size_t taskCost = 10; // Energy required per task

    if (_energy <= taskCost) {
        // Not enough energy to perform the task
        _status = "Battery Low";
        _energy = 0; // Consume all remaining energy
        // speak("task - Failed!");
        return false;
    }

    // There's enough energy, proceed with the task
    _energy -= taskCost;

    // Check if the Droid has enough experience to perform the task
    if (_memory.getExp() >= exp) {
        // Success: Task completed
        _status = *task + " - Completed!";
        _memory += exp / 2; // Gain half of the required experience points
        // speak("task - Completed!");
        return true;
    }

    // Failure: Task failed, but learning from mistakes
    _status = *task + " - Failed!";
    _memory += exp; // Learn from mistakes and gain full experience points
    // speak("task - Failed!");
    return false;
}

std::ostream& operator<<(std::ostream& os, const Droid& droid)
{
    os << "Droid '" << droid.getId() << "', " << droid.getStatus() << ", " << droid.getEnergy();
    return os;
}
