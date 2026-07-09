/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** Student.cpp
*/

#include "Student.hpp"

Student::Student(const std::string& name)
    : _name(name), _energy(100)
{
    std::cout << "Student " << _name << ": I'm ready to learn C++." << std::endl;
}

Student::~Student()
{
    std::cout << "Student " << _name << ": Wow, much learning today, very smart, such C++." << std::endl;
}

bool Student::learn(const std::string& text)
{
    if (_energy >= 42) {
        _energy -= 42;
        std::cout << "Student " << _name << ": " << text << std::endl;
        return true;
    } else {
        std::string modifiedText = text;
        size_t pos = 0;
        while ((pos = modifiedText.find("C++", pos)) != std::string::npos) {
            modifiedText.replace(pos, 3, "shit");
            pos += 4;
        }
        std::cout << "Student " << _name << ": " << modifiedText << std::endl;
        return false;
    }
}

void Student::drink(const std::string& drink)
{
    if (drink == "Red Bull") {
        std::cout << "Student " << _name << ": Red Bull gives you wings!" << std::endl;
        _energy = std::min(_energy + 32, 100);
    } else if (drink == "Monster") {
        std::cout << "Student " << _name << ": Unleash The Beast!" << std::endl;
        _energy = std::min(_energy + 64, 100);
    } else {
        std::cout << "Student " << _name << ": ah, yes... enslaved moisture." << std::endl;
        _energy = std::min(_energy + 1, 100);
    }
}

const std::string& Student::getStudentName() const
{
    return _name;
}
