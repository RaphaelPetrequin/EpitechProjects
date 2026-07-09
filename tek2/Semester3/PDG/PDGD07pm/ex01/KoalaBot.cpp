/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** KoalaBot.cpp
*/

#include "KoalaBot.hpp"
#include <iostream>
#include <string>

KoalaBot::KoalaBot(const std::string& serial)
{
    this->_serial = serial;
}

KoalaBot::~KoalaBot() {}

void KoalaBot::setParts(const Arms& arms)
{
    this->_arms = arms;
}

void KoalaBot::setParts(const Legs& legs)
{
    this->_legs = legs;
}

void KoalaBot::setParts(const Head& head)
{
    this->_head = head;
}

void KoalaBot::swapParts(Arms& arms)
{
    std::swap(this->_arms, arms);
}

void KoalaBot::swapParts(Legs& legs)
{
    std::swap(this->_legs, legs);
}

void KoalaBot::swapParts(Head& head)
{
    std::swap(this->_head, head);
}

void KoalaBot::informations() const
{
    std::cout << "[KoalaBot] " << this->_serial << std::endl;
    this->_arms.informations();
    this->_legs.informations();
    this->_head.informations();
}

bool KoalaBot::status() const
{
    return this->_arms.isFunctionnal() && this->_legs.isFunctionnal() && this->_head.isFunctionnal();
}
