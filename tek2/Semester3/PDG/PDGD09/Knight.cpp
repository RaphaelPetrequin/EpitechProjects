/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Knight.cpp
*/

#include "Knight.hpp"

Knight::Knight(const std::string &name, int power)
    : Peasant(name, power)
{
    std::cout << name << " vows to protect the kingdom." << std::endl;
}

Knight::~Knight()
{
    std::cout << _name << " takes off his armor." << std::endl;
}

// Attack: Costs 10 power points and deals 20 damage
int Knight::attack()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return 0;
    }
    if (_power < 10) {
        std::cout << _name << " is out of power." << std::endl;
        return 0;
    }
    _power -= 10;
    std::cout << _name << " strikes with his sword." << std::endl;
    return 20;
}

// Special: Costs 30 power points and deals 50 damage
int Knight::special()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return 0;
    }
    if (_power < 30) {
        std::cout << _name << " is out of power." << std::endl;
        return 0;
    }
    _power = (_power - 30) < 0 ? 0 : (_power - 30);
    std::cout << _name << " impales his enemy." << std::endl;
    return 50;
}

// Rest: Restores 50 power points
void Knight::rest()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return;
    }
    _power = std::min(_power + 50, 100);
    std::cout << _name << " eats." << std::endl;
}

void Knight::damage(int damage)
{
    Peasant::damage(damage);
}
