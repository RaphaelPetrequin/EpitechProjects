/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Toy.cpp
*/

#include "Toy.hpp"

Toy::Toy()
    : _toyType(BASIC_TOY), _name("toy"), _picture("") {}

Toy::Toy(ToyType toyType, const std::string &toyName, const std::string &filename)
    : _toyType(toyType), _name(toyName), _picture(filename) {}

Toy::Toy(const Toy &other)
    : _toyType(other._toyType), _name(other._name), _picture(other._picture) {}

Toy &Toy::operator=(const Toy &other)
{
    if (this != &other) {
        _toyType = other._toyType;
        _name = other._name;
        _picture = other._picture;
    }
    return *this;
}

Toy::~Toy() {}

Toy::ToyType Toy::getType() const
{
    return _toyType;
}

std::string Toy::getName() const
{
    return _name;
}

void Toy::setName(const std::string &newName)
{
    _name = newName;
}

bool Toy::setAscii(const std::string &filename)
{
    return _picture.getPictureFromFile(filename);
}

void Toy::setAsciiFromOperator(const std::string &filename)
{
    _picture._data = filename;
}

std::string Toy::getAscii() const
{
    return _picture._data;
}

void Toy::speak(const std::string &statement)
{
    std::cout << _name << " \"" << statement << "\"" << std::endl;
}

std::ostream &operator<<(std::ostream &os, const Toy &toy)
{
    os << toy.getName() << std::endl << toy.getAscii() << std::endl;
    return os;
}

Toy &operator<<(Toy &toy, const std::string &newPicture)
{
    toy.setAsciiFromOperator(newPicture);
    return toy;
}
