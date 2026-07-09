/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** FactoryException.hpp
*/

#pragma once

#include <string>
#include <exception>

/**
 * @brief A custom exception class for handling errors in the Factory.
 * This class extends the `IException` base class to represent errors specific
 * to the Factory operations. It prepends "Factory Error: " to the message
 * for better context and identification.
 **/
namespace raytracer
{
    class FactoryException : public std::exception
    {
    public:
        FactoryException(const std::string &message, const std::string &location)
            : _message(message), _location(location) {}

        const char *what() const noexcept override
        {
            return _message.c_str();
        }

        const std::string &where() const noexcept
        {
            return _location;
        }

    private:
        std::string _message;
        std::string _location;
    };
}
