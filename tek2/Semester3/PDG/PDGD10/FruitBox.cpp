/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** FruitBox.cpp
*/

#include "FruitBox.hpp"
#include <iostream>

FruitBox::FruitBox(unsigned int size)
    : _size(size) {}

FruitBox::~FruitBox()
{
    for (IFruit* fruit : _fruits) {
        delete fruit;
    }
}

unsigned int FruitBox::getSize() const
{
    return _size;
}

std::vector<IFruit*> FruitBox::getFruits() const
{
    return _fruits;
}

unsigned int FruitBox::nbFruits() const
{
    return _fruits.size();
}

bool FruitBox::pushFruit(IFruit* fruit)
{
    if (!fruit || _fruits.size() >= _size
    || std::find(_fruits.begin(), _fruits.end(), fruit) != _fruits.end()) {
        return false;
    }
    _fruits.push_back(fruit);
    return true;
}

IFruit* FruitBox::popFruit()
{
    if (_fruits.empty()) {
        return nullptr;
    }
    IFruit* fruit = _fruits.front();
    _fruits.erase(_fruits.begin());
    return fruit;
}

std::ostream& operator<<(std::ostream& os, const FruitBox& box)
{
    std::vector<IFruit*> fruits = box.getFruits();
    os << "[";
    for (size_t i = 0; i < fruits.size(); ++i) {
        if (i > 0) os << ", "; // Add comma between entries
        os << "[name: \"" << fruits[i]->getName()
           << "\", vitamins: " << fruits[i]->getVitamins()
           << ", peeled: " << (fruits[i]->isPeeled() ? "true" : "false") << "]";
    }
    os << "]";
    return os;
}
