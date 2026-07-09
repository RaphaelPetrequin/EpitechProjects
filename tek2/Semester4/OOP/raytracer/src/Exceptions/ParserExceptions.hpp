/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ParserException.hpp
*/

#pragma once

#include "IExceptions.hpp"

#define THROW_PARSING_EXCEPTION(msg) throw ParserException(msg, std::string(__FILE__) + ":" + std::to_string(__LINE__))

/**
 * @brief A custom exception class for handling parsing errors.
 * This class extends the `IException` base class to represent errors specific
 * to parsing operations. It prepends "Parser Error: " to the message
 * for better context and identification.
 */
class ParserException : public IException
{
    public:
        /**
         * @brief Constructs a new ParserException object.
         * This constructor initializes the exception message with "Parser Error: "
         * followed by the provided error message. It also records where the exception
         * occurred, using the `where` argument.
         * @param message The error message describing the parsing issue.
         * @param where The location (file and line) where the exception was thrown.
         */
        ParserException(const std::string &message, const std::string &where)
            : IException("Parser Error: " + message, where) {}
};
