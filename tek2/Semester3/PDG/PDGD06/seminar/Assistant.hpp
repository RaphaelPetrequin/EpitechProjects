/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** Assistant.hpp
*/

#pragma once

#include "Student.hpp"
#include <iostream>
#include <string>
#include <fstream>

class Assistant
{
    public:
        // Constructor and Destructor
        Assistant(int _ID);
        ~Assistant();

        // Member functions
        void giveDrink(Student* student, const std::string& drink);
        std::string readDrink(const std::string& studentName);
        void helpStudent(Student* student);
        void timeCheck();
        int getID();

    private:
        int _ID;
        bool _isWorking;
};
