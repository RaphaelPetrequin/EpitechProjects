/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Picture.hpp
*/

#pragma once

#include <iostream>

/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Picture.hpp
*/

#pragma once

#include <iostream>

class Picture
{
    public:
        std::string _data;

        Picture();
        Picture(const Picture &other);
        Picture &operator=(const Picture &other);
        ~Picture();

        bool getPictureFromFile(const std::string &file);
        Picture(const std::string &file);
    private:
};
