/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** Shell.hpp
*/

#pragma once

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

class Shell
{
    public:
        class Error : public std::exception
        {
            private:
                std::string message;
            public:
                explicit Error(const std::string& msg) : message(msg) {}
                const char* what() const noexcept override { return message.c_str(); }
        };

        class Warning : public std::exception
        {
            private:
                std::string message;
            public:
                explicit Warning(const std::string& msg) : message(msg) {}
                const char* what() const noexcept override { return message.c_str(); }
        };

        explicit Shell(std::istream& stream);

        void next();

        template <typename T>
        T extract();

    private:
        std::istream& input_stream;
        std::string current_line;
        std::stringstream line_stream;
};
