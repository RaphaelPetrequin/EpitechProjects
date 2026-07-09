/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** Dean.hpp
*/

#pragma once

#include "Student.hpp"
#include <iostream>
#include <string>
#include <fstream>

class Dean
{
    public:
        // Constructor and Destructor
        Dean(std::string name);
        ~Dean();

        void teachStudent(Student* student, std::string lesson);
        void timeCheck();
        const std::string& getDeanName() const;

    private:
        std::string _name;
        bool _isWorking;

        void writeReport(const std::string& studentName);
};
