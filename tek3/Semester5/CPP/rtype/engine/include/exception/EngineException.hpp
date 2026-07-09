/*
** EPITECH PROJECT, 2025
** RTypeClient
** File description:
** EngineException
*/

#pragma once

#include <exception>
#include <string>

#define THROW_ENGINE_EXCEPTION(msg) throw EngineException(msg)

class EngineException : public std::exception
{
  public:
    explicit EngineException(const std::string& message)
        : msg(message)
    {
    }

    EngineException() = default;

    virtual const char* what() const noexcept override
    {
        if (msg.empty())
            return "Engine Error";
        else
            return ("Engine Error: " + msg).c_str();
    }

  private:
    std::string msg;
};