/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Logger.hpp
*/

#pragma once

#include <sstream>
#include <fstream>
#include <string>
#include <mutex>

class Logger
{
    public:
        // Initialize logger with a path and clear existing content
        static void Init(const std::string& path)
        {
            std::lock_guard<std::mutex> lock(GetMutex());
            GetStream().open(path, std::ios::out | std::ios::trunc);
            if (!GetStream())
            {
                throw std::runtime_error("Failed to open log file: " + path);
            }
            GetPath() = path;
        }

        // Write a log message
        static void Log(const std::string& message)
        {
            std::lock_guard<std::mutex> lock(GetMutex());
            GetStream() << message << std::endl;
        }

        // Optional: access current log path
        static std::string GetLogPath()
        {
            return GetPath();
        }

        // Clean up
        static void Close()
        {
            std::lock_guard<std::mutex> lock(GetMutex());
            if (GetStream().is_open())
            {
                GetStream().close();
            }
        }

    private:
        // Disallow creating instances
        Logger() = delete;

        static std::ofstream& GetStream()
        {
            static std::ofstream stream;
            return stream;
        }

        static std::mutex& GetMutex()
        {
            static std::mutex mtx;
            return mtx;
        }

        static std::string& GetPath()
        {
            static std::string path;
            return path;
        }
};
