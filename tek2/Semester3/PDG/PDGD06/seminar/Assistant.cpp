/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** Assistant.cpp
*/

#include "Assistant.hpp"
#include <cstdio>

Assistant::Assistant(int ID)
    : _ID(ID),_isWorking(false)
{
    std::cout << "Assistant " << _ID << ": 'morning everyone *sip coffee*" << std::endl;
}

Assistant::~Assistant()
{
    std::cout << "Assistant " << _ID << ": see you tomorrow at 9.00 *sip coffee*" << std::endl;
}

void Assistant::giveDrink(Student* student, const std::string& drink)
{
    std::cout << "Assistant " << _ID << ": drink this, " << student->getStudentName() << " *sip coffee*" << std::endl;
    student->drink(drink);
}

std::string Assistant::readDrink(const std::string& studentName)
{
    std::string filename = studentName + ".drink";
    std::ifstream file(filename);
    std::string drink;

    if (!file)
        return "";
    std::getline(file, drink);
    std::remove(filename.c_str());
    std::cout << "Assistant " << _ID << ": " << studentName << " needs a " << drink << " *sip coffee*" << std::endl;
    return drink;
}

void Assistant::helpStudent(Student* student)
{
    std::string drink = readDrink(student->getStudentName());

    if (!drink.empty()) {
        giveDrink(student, drink);
    } else {
        std::cout << "Assistant " << _ID << ": " << student->getStudentName() << " seems fine *sip coffee*" << std::endl;
    }
}

void Assistant::timeCheck()
{
    if (_isWorking) {
        std::cout << "Assistant " << _ID << ": Enough teaching for today *sip coffee*" << std::endl;
        _isWorking = false;
    } else {
        std::cout << "Assistant " << _ID << ": Time to teach some serious business *sip coffee*" << std::endl;
        _isWorking = true;
    }
}

int Assistant::getID()
{
    return _ID;
}
