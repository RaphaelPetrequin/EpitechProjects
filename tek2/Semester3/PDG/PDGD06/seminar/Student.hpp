/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** Student.hpp
*/

#pragma once

#include <iostream>
#include <string>

class Student
{
    public:
        // Constructor and Destructor
        Student(const std::string& name);
        ~Student();

        // Member functions
        bool learn(const std::string& text);
        void drink(const std::string& drink);
        const std::string& getStudentName() const;

    private:
        std::string _name;
        int _energy;
};
