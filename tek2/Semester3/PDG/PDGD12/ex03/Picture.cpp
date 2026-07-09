/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Picture.cpp
*/

#include "Picture.hpp"
#include <string>
#include <fstream>
#include <sstream>

bool Picture::getPictureFromFile(const std::string &file)
{
    std::ifstream infile(file, std::ios::in);
    if (!infile.is_open()) {
        _data = "ERROR";
        return false;
    }
    std::ostringstream buffer;
    buffer << infile.rdbuf();
    _data = buffer.str();
    return true;
}

Picture::Picture() : _data("") {}

Picture::Picture(const std::string &file = "")
    : _data("")
{
    if (!file.empty()) {
        getPictureFromFile(file);
    }
}

Picture::Picture(const Picture &other)
    : _data(other._data) {}

Picture &Picture::operator=(const Picture &other)
{
    if (this != &other) {
        _data = other._data;
    }
    return *this;
}

Picture::~Picture() {}
