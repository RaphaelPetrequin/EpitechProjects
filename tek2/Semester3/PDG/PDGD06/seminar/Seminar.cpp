/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** Seminar.cpp
*/

#include "Seminar.hpp"
#include <iostream>
#include <algorithm>

Seminar::Seminar() : dean(nullptr) {}

Seminar::~Seminar() {}

void Seminar::addDean(Dean* newDean)
{
    if (dean) {
        std::cout << "Seminar: There can only be one Dean of Studies." << std::endl;
    } else {
        dean = newDean;
        std::cout << "Seminar: " << "Dean " << dean->getDeanName() << " is here." << std::endl;
    }
}

void Seminar::addAssistant(Assistant* newAssistant)
{
    if (std::find(assistants.begin(), assistants.end(), newAssistant) != assistants.end()) {
        std::cout << "Seminar: Assistant " << newAssistant->getID() << " is already registered." << std::endl;
    } else if (assistants.size() >= 2) {
        std::cout << "Seminar: There is only room for two Teaching Assistants." << std::endl;
    } else {
        assistants.push_back(newAssistant);
        std::cout << "Seminar: Assistant " << newAssistant->getID() << " joined the pedagogical team." << std::endl;
    }
}

void Seminar::addStudent(Student* newStudent)
{
    if (std::find(students.begin(), students.end(), newStudent) != students.end()) {
        std::cout << "Seminar: Student " << newStudent->getStudentName() << " is already registered." << std::endl;
    } else if (students.size() >= 5) {
        std::cout << "Seminar: There is only room for five Students." << std::endl;
    } else {
        students.push_back(newStudent);
        std::cout << "Seminar: Student " << newStudent->getStudentName() << " joined the seminar." << std::endl;
    }
}

void Seminar::run()
{
    if (!dean || assistants.empty() || students.empty()) {
        std::cout << "Seminar: A C++ seminar needs at least one Dean of Studies, one Assistant and one Student." << std::endl;
        return;
    }

    std::cout << "Seminar: Begining 6th day of seminar." << std::endl;
    std::cout << "Dean of Studies: " << dean->getDeanName() << std::endl;

    std::cout << "Teaching assistants: ";
    for (size_t i = 0; i < assistants.size(); ++i) {
        std::cout << assistants[i]->getID();
        if (i < assistants.size() - 1) std::cout << ", ";
    }
    std::cout << std::endl;

    std::cout << "Students: ";
    for (size_t i = 0; i < students.size(); ++i) {
        std::cout << students[i]->getStudentName();
        if (i < students.size() - 1) std::cout << ", ";
    }
    std::cout << std::endl;

    dean->timeCheck();
    for (auto assistant : assistants) assistant->timeCheck();

    size_t assistantCount = assistants.size();
    for (size_t time = 0; time < 5; ++time) {
        for (size_t i = 0; i < students.size(); ++i) {
            dean->teachStudent(students[i], "I'm learning C++!");
            assistants[(i + time) % assistantCount]->helpStudent(students[i]);
        }
    }
    dean->timeCheck();
    for (auto assistant : assistants) assistant->timeCheck();
}
