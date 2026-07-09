/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** IExecptions.hpp
*/

#pragma once

#include <exception>
#include <string>

#define here "At " + std::string(__FILE__) + ":" + std::to_string(__LINE__)

namespace nts
{
    class IException : public std::exception
    {
        public:
            IException(const std::string &message, const std::string &where)
                : _message(message), _where(where) {}

            virtual ~IException() noexcept override = default;

            const char *what() const noexcept override { return _message.c_str(); }
            const char *where() const noexcept { return _where.c_str(); }

        private:
            std::string _message;
            std::string _where;
    };
}
