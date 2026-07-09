/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** Exam.hpp
*/

#pragma once

#include <iostream>

class Exam
{
    public:
        using Action = void (Exam::*)(int);
        Exam(bool *cheating);
        bool isCheating() const;
        void start(int numVessels);
        Action kobayashiMaru;
        static bool cheat;
    private:
        bool *_cheat;
};
