/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** ComponentNotFoundException
*/

#pragma once

#include "exception/EngineException.hpp"

#define ASSERT_COMPONENT_EXISTS(condition, msg)                                                        \
    if (!(condition))                                                                                  \
    {                                                                                                  \
        throw ComponentNotFoundException(msg, std::string(__FILE__) + ":" + std::to_string(__LINE__)); \
    }

#define THROW_COMPONENT_NOT_FOUND_EXCEPTION(msg) throw ComponentNotFoundException(msg, std::string(__FILE__) + ":" + std::to_string(__LINE__))

class ComponentNotFoundException : public EngineException
{
  private:
    const std::string _message;
    const std::string _location;

  public:
    ComponentNotFoundException(const std::string& message, const std::string& where)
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