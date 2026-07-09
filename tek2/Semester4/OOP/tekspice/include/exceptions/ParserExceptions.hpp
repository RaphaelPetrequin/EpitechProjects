/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** ParserExceptions.hpp
*/

#pragma once

#include "IExceptions.hpp"

namespace parser
{
    class ParsingException : public nts::IException
    {
        public:
            ParsingException(const std::string &message, const std::string &where)
                : IException("Parsing Error: " + message, where) {}
    };
}
