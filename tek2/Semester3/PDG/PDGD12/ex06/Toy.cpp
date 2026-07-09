/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Toy.cpp
*/

#include "Toy.hpp"

Toy::Toy()
    : _toyType(BASIC_TOY), _name("toy"), _picture(""), _lastError() {}

Toy::Toy(ToyType toyType, const std::string &toyName, const std::string &filename)
    : _toyType(toyType), _name(toyName), _picture(filename), _lastError() {}

Toy::Toy(const Toy &other)
    : _toyType(other._toyType), _name(other._name),
    _picture(other._picture), _lastError(other._lastError) {}

Toy &Toy::operator=(const Toy &other)
{
    if (this != &other) {
        _toyType = other._toyType;
        _name = other._name;
        _picture = other._picture;
        _lastError = other._lastError;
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
    if (!_picture.getPictureFromFile(filename))
    {
        _lastError = Error(Error::PICTURE, "setAscii");
        return false;
    }
    return true;
}

void Toy::setAsciiFromOperator(const std::string &filename)
{
    _picture._data = filename;
}

std::string Toy::getAscii() const
{
    return _picture._data;
}

bool Toy::speak(const std::string &statement)
{
    std::cout << _name << " \"" << statement << "\"" << std::endl;
    return true;
}

bool Toy::speak_es(const std::string &statement)
{
    if (this->getType() != BUZZ)
    {
        _lastError = Error(Error::SPEAK, "speak_es");
        return false;
    }
    std::cout << "BUZZ: " << getName() << " senorita" << " \"" << statement << "\"" << " senorita" << std::endl;
    return true;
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

std::string Toy::Error::what() const
{
    switch (type)
    {
    case PICTURE:
        return "bad new illustration";
    case SPEAK:
        return "wrong mode";
    default:
        return "";
    }
}

std::string Toy::Error::where() const
{
    return _where;
}
