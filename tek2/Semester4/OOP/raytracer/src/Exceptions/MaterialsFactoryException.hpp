/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** MaterialFactoryException.hpp
*/

#pragma once

#include "FactoryException.hpp"

#define THROW_MATERIALFACTORY_EXCEPTION(msg) throw raytracer::MaterialFactoryException(msg, std::string(__FILE__) + ":" + std::to_string(__LINE__))

/**
 * @brief A custom exception class for handling errors in the MaterialFactory.
 * This class extends the `IException` base class to represent errors specific
 * to the MaterialFactory operations. It prepends "MaterialFactory Error: " to the message
 * for better context and identification.
 **/
namespace raytracer
{
    class MaterialFactoryException : public FactoryException
    {
        public:
            MaterialFactoryException(const std::string &message, const std::string &location)
                : FactoryException("[MaterialFactory] " + message, location) {}
    };
}

