/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** Parts.cpp
*/

#include "Parts.hpp"

Arms::Arms(const std::string& serial, bool functionnal)
{
    this->_serial = serial;
    this->_functionnal = functionnal;
}

const std::string& Arms::serial() const
{
    return this->_serial;
}

bool Arms::isFunctionnal() const
{
    return this->_functionnal;
}

void Arms::informations() const
{
    std::cout << "\t[Parts] Arms " << this->_serial << " status : "
              << (this->_functionnal ? "OK" : "KO") << std::endl;
}

Legs::Legs(const std::string& serial, bool functionnal)
{
    this->_serial = serial;
    this->_functionnal = functionnal;
}

const std::string& Legs::serial() const
{
    return this->_serial;
}

bool Legs::isFunctionnal() const
{
    return this->_functionnal;
}

void Legs::informations() const
{
    std::cout << "\t[Parts] Legs " << this->_serial << " status : "
              << (this->_functionnal ? "OK" : "KO") << std::endl;
}

Head::Head(const std::string& serial, bool functionnal)
{
    this->_serial = serial;
    this->_functionnal = functionnal;
}

const std::string& Head::serial() const
{
    return this->_serial;
}

bool Head::isFunctionnal() const
{
    return this->_functionnal;
}

void Head::informations() const
{
    std::cout << "\t[Parts] Head " << this->_serial << " status : "
              << (this->_functionnal ? "OK" : "KO") << std::endl;
}
