/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** Seminar.hpp
*/

#include "Dean.hpp"
#include "Assistant.hpp"
#include<iostream>
#include<cstdlib>
#include<vector>

class Seminar {

    public:
        Seminar();
        ~Seminar();

        void addDean(Dean* newDean);
        void addAssistant(Assistant* newAssistant);
        void addStudent(Student* newStudent);
        void run();

    private:
        Dean* dean = nullptr;
        std::vector<Assistant*> assistants;
        std::vector<Student*> students;
};