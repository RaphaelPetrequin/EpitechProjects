/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** ToyStory.hpp
*/

#pragma once

#include "Toy.hpp"
#include <fstream>
#include <iostream>
#include <string>

class ToyStory {
public:
    static void tellMeAStory(
        const std::string &filename,
        Toy &toy1,
        bool (Toy::*func1)(const std::string &),
        Toy &toy2,
        bool (Toy::*func2)(const std::string &)
    );
};
