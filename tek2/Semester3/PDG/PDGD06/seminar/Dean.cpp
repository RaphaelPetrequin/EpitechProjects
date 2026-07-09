/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** Dean.cpp
*/

#include "Dean.hpp"

Dean::Dean(std::string name)
    : _name(name), _isWorking(true)
{
    std::cout << "Dean " << _name << ": I'm Dean " << _name << "! How do you do, fellow kids?" << std::endl;
}

Dean::~Dean()
{
    std::cout << "Dean " << _name << ": Time to go home." << std::endl;
}

void Dean::teachStudent(Student* student, std::string lesson)
{
    if (!student->learn(lesson)) {
        std::cout << "Dean " << _name << ": All work and no play makes " << student->getStudentName() << " a dull student." << std::endl;
        writeReport(student->getStudentName());
    }
}

void Dean::writeReport(const std::string& studentName)
{
    static const char* drinks[] = {"Cristaline", "Monster", "Evian", "Red Bull", "Sierra Springs"};
    std::string drink = drinks[std::rand() % 5];

    std::ofstream report(studentName + ".drink");
    if (report.is_open()) {
        report << drink;
        report.close();
    } else {
        std::cerr << "Dean " << _name << ": Failed to write report for " << studentName << "." << std::endl;
    }
}

void Dean::timeCheck()
{
    if (_isWorking) {
        std::cout << "Dean " << _name << ": Where is everyone?" << std::endl;
        _isWorking = false;
    } else {
        std::cout << "Dean " << _name << ": Don't forget to close the windows when you leave." << std::endl;
        _isWorking = true;
    }
}

const std::string& Dean::getDeanName() const
{
    return _name;
}
