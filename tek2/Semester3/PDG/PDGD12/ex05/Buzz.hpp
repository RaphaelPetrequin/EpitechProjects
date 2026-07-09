/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Buzz.hpp
*/

#pragma once

#include "Toy.hpp"

class Buzz : public Toy
{
    public:
        Buzz(const std::string &name, const std::string &filename = "");

        std::string getName() const override { return _name; }

        std::string getAscii() const override { return _picture._data; }

        void speak(const std::string &statement) override;
        // bool speak_es(const std::string &statement, Error &error) override;
};
