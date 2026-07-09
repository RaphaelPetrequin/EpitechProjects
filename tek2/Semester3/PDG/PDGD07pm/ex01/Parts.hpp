/*
** EPITECH PROJECT, 2025
** Day07PM
** File description:
** Parts.hpp
*/

#pragma once

#include <string>
#include <iostream>

class Arms
{
    private:
        std::string _serial;
        bool _functionnal;

    public:
        Arms(const std::string& serial = "A-01", bool functionnal = true);

        const std::string& serial() const;
        bool isFunctionnal() const;
        void informations() const;
};

class Legs
{
    private:
        std::string _serial;
        bool _functionnal;

    public:
        Legs(const std::string& serial = "L-01", bool functionnal = true);

        const std::string& serial() const;
        bool isFunctionnal() const;
        void informations() const;
};

class Head
{
    private:
        std::string _serial;
        bool _functionnal;

    public:
        Head(const std::string& serial = "H-01", bool functionnal = true);

        const std::string& serial() const;
        bool isFunctionnal() const;
        void informations() const;
};
