/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** Shell.cpp
*/

#include "Shell.hpp"

Shell::Shell(std::istream& stream) : input_stream(stream) {}

void Shell::next()
{
    if (!std::getline(input_stream, current_line))
    {
        if (input_stream.eof())
        {
            throw Error("End of input");
        }
        else
        {
            throw Error("Input failed");
        }
    }
    line_stream.str(current_line);
    line_stream.clear();
}

template <typename T>
T Shell::extract()
{
    T value;
    if (!(line_stream >> value))
    {
        throw Warning("Invalid conversion");
    }
    return value;
}

template int Shell::extract<int>();
template double Shell::extract<double>();
template std::string Shell::extract<std::string>();

