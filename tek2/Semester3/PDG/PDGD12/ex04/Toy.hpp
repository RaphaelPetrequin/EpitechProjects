/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD12-raphael.petrequin
** File description:
** Toy.hpp
*/

#pragma once

#include "Picture.hpp"
#include <iostream>

class Toy
{
    public:
        enum ToyType
        {
            BASIC_TOY,
            ALIEN,
            BUZZ,
            WOODY
        };

    protected:
        ToyType _toyType;
        std::string _name;
        Picture _picture;

    public:
        Toy();
        Toy(ToyType toyType, const std::string &toyName, const std::string &filename = "");
        Toy(const Toy &other);
        Toy &operator=(const Toy &other);
        virtual ~Toy();

        ToyType getType() const;
        virtual std::string getName() const;
        void setName(const std::string &newName);
        bool setAscii(const std::string &filename);
        void setAsciiFromOperator(const std::string &filename);
        virtual std::string getAscii() const;

        virtual void speak(const std::string &statement);
};

std::ostream &operator<<(std::ostream &os, const Toy &toy);

Toy &operator<<(Toy &toy, const std::string &newPicture);
