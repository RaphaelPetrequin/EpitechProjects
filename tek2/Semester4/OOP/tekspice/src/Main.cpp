/*
** EPITECH PROJECT, 2024
** Bs_NanoTekSpice
** File description:
** Main.cpp
*/

#include <iostream>
#include <memory>
#include "Terminal.hpp"
#include "Parser.hpp"
#include "Components.hpp"
#include "Circuit.hpp"
#include "InputExceptions.hpp"

int main(int argc, char *argv[])
{
    try
    {
        if (argc != 2)
        {
            throw input::InputException("Two arguments are needed", here);
        }
    }
    catch(const input::InputException& e)
    {
        std::cerr << e.what() << std::endl << e.where() << '\n';
        _Exit(84);
    }

    std::pair<type::Chipset, type::Link> fileValues = parser::Parser::parser(argv[1]);

    nts::Circuit circuit(fileValues);
    terminal::Terminal terminal(circuit);

    terminal.run();
    return 0;
}
