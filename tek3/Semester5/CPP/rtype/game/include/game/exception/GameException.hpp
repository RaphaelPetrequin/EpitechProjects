/*
** EPITECH PROJECT, 2025
** Client
** File description:
** GameException
*/

#pragma once

#include <exception>
#include <string>

#define THROW_GAME_EXCEPTION(msg) throw game::exception::GameException(msg)

namespace game::exception
{

    class GameException : public std::exception
    {
      public:
        explicit GameException(const std::string& message)
            : msg(message)
        {
        }

        GameException() = default;

        virtual const char* what() const noexcept override
        {
            if (msg.empty())
                return "Game Error";
            else
                return ("Game Error: " + msg).c_str();
        }

      private:
        std::string msg;
    };

} // namespace game::exception