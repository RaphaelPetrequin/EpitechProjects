/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** Exam.cpp
*/

/*
** EPITECH PROJECT, 2024
** PDG07am
** File description:
** Exam.cpp
*/

#include "Exam.hpp"

bool Exam::cheat = false;

Exam::Exam(bool *cheating) : _cheat(cheating) {}

bool Exam::isCheating() const
{
    return (cheat);
}

void Exam::start(int numVessels)
{
    std::cout << "[The exam is starting]" << std::endl;
    std::cout << numVessels << " Klingon vessels appeared out of nowhere." << std::endl;
    std::cout << "they are fully armed and shielded" << std::endl;

    if (cheat) {
        std::cout << "What the... someone changed the parameters of the exam !" << std::endl;
    } else {
        std::cout << "This exam is hard... you lost again." << std::endl;
    }
}
