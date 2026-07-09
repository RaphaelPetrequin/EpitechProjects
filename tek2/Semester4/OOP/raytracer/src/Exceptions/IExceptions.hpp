/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IException.hpp
*/

#pragma once

#include <exception>
#include <string>
#include <sstream>

/**
 * @brief Generates a formatted string that includes the source file and line number.
 * This function is used to easily include the location where an exception occurred.
 * It combines the provided `file` and `line` arguments into a formatted string.
 *
 * @param file The file name where the exception was thrown.
 * @param line The line number where the exception was thrown.
 * @return A formatted string indicating the file and line number.
 */
inline std::string makeHere(const char *file, int line)
{
    std::ostringstream oss;
    oss << "At " << file << ":" << line;
    return oss.str();
}

// Define a macro that calls makeHere() with the current file and line
#define HERE makeHere(__FILE__, __LINE__)

/**
 * @brief A base exception class for custom exception handling.
 * This class extends std::exception and adds an additional `where` field
 * to describe where the exception occurred, along with the usual `message`.
 */
class IException : public std::exception
{
    public:
        /**
         * @brief Construct a new IException object.
         * @param message The exception message that describes the error.
         * @param where The location (file and line) where the exception was thrown.
         */
        IException(const std::string &message, const std::string &where)
            : _message(message), _where(where) {}

        /**
         * @brief Virtual destructor for IException.
         * Ensures proper cleanup in derived classes.
         */
        virtual ~IException() noexcept override = default;

        /**
         * @brief Returns the error message.
         * This overrides the std::exception `what()` function to return
         * the message describing the exception.
         *
         * @return The error message as a C-string.
         */
        const char *what() const noexcept override { return _message.c_str(); }

        /**
         * @brief Returns the location where the exception occurred.
         * This function returns a string describing the file and line number
         * where the exception was thrown.
         *
         * @return The location string (file:line).
         */
        const char *where() const noexcept { return _where.c_str(); }

    private:
        std::string _message; ///< The error message.
        std::string _where;   ///< The location where the exception was thrown.
};
