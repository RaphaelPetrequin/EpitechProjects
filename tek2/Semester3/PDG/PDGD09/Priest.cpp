/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Priest.cpp
*/

#include "Priest.hpp"

#include "Priest.hpp"

Priest::Priest(const std::string &name, int power)
    : Peasant(name, power), Enchanter(name, power)
{
    std::cout << name << " enters in the order." << std::endl;
}

Priest::~Priest()
{
    std::cout << _name << " finds peace." << std::endl;
}

int Priest::attack()
{
    return Enchanter::attack();
}

int Priest::special()
{
    return Enchanter::special();
}

void Priest::rest()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return;
    }
    _power = 100;
    _health = 100;
    std::cout << _name << " prays." << std::endl;
}

void Priest::damage(int damage)
{
    Peasant::damage(damage);
}
