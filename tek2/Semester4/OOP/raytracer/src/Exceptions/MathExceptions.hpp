/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** MathException.hpp
*/

#pragma once

#include "IExceptions.hpp"

/**
 * @brief A custom exception class for handling mathematical errors.
 * This class extends the `IException` base class to represent errors specific
 * to mathematical operations. It prepends "Math Error: " to the message
 * for better context and identification.
 */
class MathException : public IException
{
    public:
        /**
         * @brief Constructs a new MathException object.
         * This constructor initializes the exception message with "Math Error: "
         * followed by the provided error message. It also records where the exception
         * occurred, using the `where` argument.
         * @param message The error message describing the mathematical issue.
         * @param where The location (file and line) where the exception was thrown.
         */
        MathException(const std::string &message, const std::string &where)
            : IException("Math Error: " + message, where) {}
};
