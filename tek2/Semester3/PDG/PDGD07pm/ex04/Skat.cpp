/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** Skat.cpp
*/

#include "Skat.hpp"
#include "Phaser.hpp"
#include "KreogCom.hpp"

Skat::Skat(const std::string &name, int stimPaks, int serial, int x, int y, Phaser::AmmoType type)
    : _name(name), _stimPaks(stimPaks), _phaser(20, type), _kreogCom(x, y, serial) {}

Skat::~Skat() {}

int& Skat::stimPaks()
{
    return(this->_stimPaks);
}

const std::string& Skat::name() const
{
    return(this->_name);
}

void Skat::shareStimPaks(int nb, int& stock)
{
    if (nb <= this->_stimPaks)
    {
        stock += nb;
        this->_stimPaks -= nb;
        std::cout << "Keep the change." << std::endl;
    }
    else
    {
        std::cout << "Don't be greedy" << std::endl;
    }
}

void Skat::addStimPaks(unsigned int nb)
{
    if (nb == 0)
    {
        std::cout << "Hey boya, did you forget something?" << std::endl;
    }
    else
    {
        this->_stimPaks += nb;
    }
}

void Skat::useStimPaks()
{
    if (this->_stimPaks == 0)
    {
        std::cout << "Mediiiiiic" << std::endl;
    }
    else
    {
        this->_stimPaks -= 1;
        std::cout << "Time to kick some ass and chew bubble gum." << std::endl;
    }
}

void Skat::status() const
{
    std::cout << "Soldier " << this->_name << " reporting " << this->_stimPaks << " stimpaks remaining sir!" << std::endl;
}

void Skat::fire()
{
    _phaser.fire();
}

void Skat::locate() const
{
    _kreogCom.locateSquad();
}

void Skat::reload()
{
    std::cout << "Reloading..." << std::endl;
    _phaser.reload();
}

KreogCom &Skat::com()
{
    return _kreogCom;
}
