/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** HittableFactoryException.hpp
*/

#pragma once

#include "FactoryException.hpp"

#define THROW_HITTABLEFACTORY_EXCEPTION(msg) throw raytracer::HittableFactoryException(msg, std::string(__FILE__) + ":" + std::to_string(__LINE__))

/**
 * @brief A custom exception class for handling errors in the HittableFactory.
 * This class extends the `IException` base class to represent errors specific
 * to the HittableFactory operations. It prepends "HittableFactory Error: " to the message
 * for better context and identification.
 **/
namespace raytracer
{
    class HittableFactoryException : public FactoryException
    {
        public:
            HittableFactoryException(const std::string &message, const std::string &location)
                : FactoryException("[HittableFactory] " + message, location) {}
    };
}
