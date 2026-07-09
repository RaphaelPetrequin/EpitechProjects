/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** KreogCom.cpp
*/

#include "KreogCom.hpp"

KreogCom::KreogCom(int x, int y, int serial) : m_serial(serial), _x(x), _y(y), _next(nullptr), _prev(nullptr)
{
    // std::cout << "KreogCom " << m_serial << " initialized" << std::endl;
}

KreogCom::~KreogCom()
{
    std::cout << "KreogCom " << m_serial << " shutting down" << std::endl;

    if (_prev) {
        _prev->_next = _next;
    }
    if (_next) {
        _next->_prev = _prev;
    }
}

void KreogCom::addCom(int x, int y, int serial)
{
    KreogCom *newNode = new KreogCom(x, y, serial);
    newNode->_next = _next;
    newNode->_prev = this;

    if (_next) {
        _next->_prev = newNode;
    }
    _next = newNode;
}

void KreogCom::removeCom()
{
    if (!_next) {
        return; // Nothing to remove
    }

    KreogCom *toDelete = _next;

    _next = _next->_next; // Connect current to the node after the next
    if (_next) {
        _next->_prev = this; // Connect the new next back to current
    }

    delete toDelete; // Safely delete the old next node
}

KreogCom *KreogCom::getCom() const
{
    return(_next);
}

KreogCom *KreogCom::getNext() const
{
    return _next;
}

KreogCom *KreogCom::getPrev() const
{
    return _prev;
}

// Print information about the current node
void KreogCom::ping() const
{
    std::cout << "KreogCom " << m_serial << " currently at " << _x << " " << _y << std::endl;
}

void KreogCom::locateSquad() const
{
    if (_prev)
        this->ping();
    if (this->_next)
        this->_next->locateSquad();
    if (!_prev)
        this->ping();
}

void KreogCom::addCom(KreogCom *com)
{
    if (com) {
        com->_next = _next;
        com->_prev = this;

        if (_next) {
            _next->_prev = com;
        }
        _next = com;
    }
}
