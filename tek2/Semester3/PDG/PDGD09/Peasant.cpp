/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD09-raphael.petrequin
** File description:
** Peasant.cpp
*/

#include "Peasant.hpp"
#include "PoisonPotion.hpp"
#include "HealthPotion.hpp"
#include "PowerPotion.hpp"

Peasant::Peasant(const std::string &name, int power)
    : _name(name), _power(power), _health(_max_points)
{
    std::cout << _name << " goes for an adventure." << std::endl;
}

Peasant::~Peasant()
{
    std::cout << _name << " is back to his crops." << std::endl;
}


const std::string &Peasant::getName() const
{
    return _name;
}

int Peasant::getPower() const
{
    return _power;
}

int Peasant::getHp() const
{
    return _health;
}

void Peasant::setPower(int power)
{
    int pow = power > 100 ? 100 : power;
    _power = pow;
}

void Peasant::setHp(int health)
{
    int hp = (health > 100 ? 100 : health);
    _health = hp;
}

int Peasant::attack()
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
    std::cout << _name << " tosses a stone." << std::endl;
    return 5;
}

int Peasant::special()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return 0;
    }
    std::cout << _name << " doesn't know any special move." << std::endl;
    return 0;
}

void Peasant::rest()
{
    if (_health == 0) {
        std::cout << _name << " is out of combat." << std::endl;
        return;
    }
    _power = (_power + 30) > 100 ? 100 : (_power + 30);
    std::cout << _name << " takes a nap." << std::endl;
}

void Peasant::damage(int damage)
{
    _health = (_health - damage) < 0 ? 0 : (_health - damage);
    if (_health == 0) {
         std::cout << _name << " is out of combat." << std::endl;
        return;
    }
    std::cout << _name << " takes " << damage << " damage." << std::endl;
}

void Peasant::drink(const HealthPotion& potion)
{
    potion.apply(this, 1);
}

void Peasant::drink(const PowerPotion& potion)
{
    potion.apply(this, 1);
}

void Peasant::drink(const PoisonPotion& potion)
{
    potion.apply(this, 1);
}

void Peasant::drink(IPotion& potion)
{
    potion.apply(this, 0);
    std::cout << _name << " drinks a mysterious potion." << std::endl;
}
