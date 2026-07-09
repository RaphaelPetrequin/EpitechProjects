/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Enchanter.cpp
*/

#include "Enchanter.hpp"

Enchanter::Enchanter(const std::string &name, int power)
    : Peasant(name, power)
{
    std::cout << name << " learns magic from his spellbook." << std::endl;
}

Enchanter::~Enchanter()
{
    std::cout << _name << " closes his spellbook." << std::endl;
}

int Enchanter::attack()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return 0;
    }
    std::cout << _name << " doesn't know how to fight." << std::endl;
    return 0;
}

int Enchanter::special()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return 0;
    }
    if (_power < 50) {
        std::cout << _name << " is out of power." << std::endl;
        return 0;
    }
    _power = (_power - 50) < 0 ? 0 : (_power - 50);
    std::cout << _name << " casts a fireball." << std::endl;
    return 99;
}

void Enchanter::rest()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return;
    }
    _power = std::min(_power + 100, 100);
    std::cout << _name << " meditates." << std::endl;
}

void Enchanter::damage(int damage)
{
    return Peasant::damage(damage);
}
