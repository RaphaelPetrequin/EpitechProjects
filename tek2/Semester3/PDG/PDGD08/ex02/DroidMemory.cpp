/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD08-raphael.petrequin
** File description:
** DroidMemory.cpp
*/

#include "DroidMemory.hpp"

DroidMemory::DroidMemory(size_t fingerprint, size_t exp)
    : _fingerprint(fingerprint), _exp(exp) {}

size_t DroidMemory::getFingerprint() const { return _fingerprint; }

size_t DroidMemory::getExp() const { return _exp; }

void DroidMemory::setFingerprint(size_t fingerprint) { _fingerprint = fingerprint; }

void DroidMemory::setExp(size_t exp) { _exp = exp; }

bool DroidMemory::operator==(const DroidMemory &other) const {
    return _fingerprint == other._fingerprint && _exp == other._exp;
}

bool DroidMemory::operator!=(const DroidMemory &other) const {
    return !(*this == other);
}

bool DroidMemory::operator<(const DroidMemory &other) const {
    return _exp < other._exp;
}

bool DroidMemory::operator>(const DroidMemory &other) const {
    return _exp > other._exp;
}

bool DroidMemory::operator<=(const DroidMemory &other) const {
    return _exp <= other._exp;
}

bool DroidMemory::operator>=(const DroidMemory &other) const {
    return _exp >= other._exp;
}

// Comparison with size_t (exp value)
bool DroidMemory::operator<(size_t exp) const {
    return _exp < exp;
}

bool DroidMemory::operator>(size_t exp) const {
    return _exp > exp;
}

bool DroidMemory::operator<=(size_t exp) const {
    return _exp <= exp;
}

bool DroidMemory::operator>=(size_t exp) const {
    return _exp >= exp;
}

DroidMemory& DroidMemory::operator<<(const DroidMemory& other)
{
    _exp += other.getExp();
    _fingerprint ^= other.getFingerprint();
    return *this;
}

DroidMemory& DroidMemory::operator>>(DroidMemory& other)
{
    return other << *this;
}

DroidMemory& DroidMemory::operator+=(const DroidMemory& other)
{
    *this << other;  // Use operator<< for chaining
    return *this;
}

DroidMemory& DroidMemory::operator+=(size_t exp)
{
    _exp += exp;
    _fingerprint ^= exp;
    return *this;  // Return reference for chaining
}

DroidMemory DroidMemory::operator+(const DroidMemory& other) const
{
    DroidMemory temp = *this;
    temp += other;  // Use operator+= for chaining
    return temp;
}

DroidMemory DroidMemory::operator+(size_t exp) const
{
    DroidMemory temp = *this;
    temp += exp;  // Use operator+= for chaining
    return temp;
}

std::ostream& operator<<(std::ostream& os, const DroidMemory& memory)
{
    os << "DroidMemory '" << memory.getFingerprint() << "', " << memory.getExp();
    return os;
}
