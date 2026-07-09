/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** DLLoaderException
*/

#pragma once

#include "game/exception/GameException.hpp"

#define THROW_DLLOADER_EXCEPTION(msg) throw game::exception::DLLoaderException(msg, std::string(__FILE__) + ":" + std::to_string(__LINE__))

namespace game::exception
{

    /**
     * DLLoaderException class: exception for dynamic library loading errors
     * Inherits from GameException
     * what()  returns the error message
     * where() returns the location (file:line) of the error
     */
    class DLLoaderException : public GameException
    {
      private:
        const std::string _message;
        const std::string _location;

      public:
        DLLoaderException(const std::string& message, const std::string& where)
            : _message(message), _location(where)
        { }

        const char* what() const noexcept override
        {
            return _message.c_str();
        }

        const char* where() const noexcept
        {
            return _location.c_str();
        }
    };

} // namespace game::exception