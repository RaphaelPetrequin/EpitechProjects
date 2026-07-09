/*
** EPITECH PROJECT, 2025
** Client
** File description:
** ClientException
*/

#pragma once

#include <exception>
#include <string>

#define THROW_CLIENT_EXCEPTION(msg) throw ClientException(msg)

class ClientException : public std::exception
{
  public:
    explicit ClientException(const std::string& message)
        : msg(message)
    {
    }

    ClientException() = default;

    virtual const char* what() const noexcept override
    {
        if (msg.empty())
            return "Client Error";
        else
            return ("Client Error: " + msg).c_str();
    }

  private:
    std::string msg;
};