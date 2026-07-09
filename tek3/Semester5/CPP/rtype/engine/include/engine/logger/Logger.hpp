#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <iostream>
#include <string>

namespace engine::logger
{
    enum class LogLevel
    {
        LOG_INFO,
        LOG_WARNING,
        LOG_ERROR,
        LOG_DEBUG
    };

    enum class LogOutput
    {
        CONSOLE,
        FILE,
        PERF_FILE
    };

    class Logger
    {
      private:
        FILE*       fd;
        FILE*       perfFd;
        std::string logFileName;
        std::string perfLogFileName;

        Logger(std::string logFile, std::string perfLogFile)
            : logFileName(logFile), perfLogFileName(perfLogFile)
        {
#ifdef _WIN32
            errno_t err1 = fopen_s(&fd, logFileName.c_str(), "w");
            if (err1 != 0)
            {
                fd = nullptr;
            }

            errno_t err2 = fopen_s(&perfFd, perfLogFileName.c_str(), "w");
            if (err2 != 0)
            {
                perfFd = nullptr;
            }
#else
            fd     = fopen(logFileName.c_str(), "w");
            perfFd = fopen(perfLogFileName.c_str(), "w");
#endif
        }

        ~Logger()
        {
            if (fd)
                fclose(fd);
            if (perfFd)
                fclose(perfFd);
        }

      public:
        Logger(const Logger&)            = delete;
        Logger& operator=(const Logger&) = delete;

        static Logger& getClientLogger()
        {
            static Logger client("client.log", "client.perf.log");
            return client;
        }

        static Logger& getServerLogger()
        {
            static Logger server("server.log", "server.perf.log");
            return server;
        }

        void log(const std::string& message,
                 LogLevel           level  = LogLevel::LOG_INFO,
                 LogOutput          output = LogOutput::CONSOLE)
        {
            FILE* outputFile = nullptr;
            if (output == LogOutput::FILE)
                outputFile = fd;
            else if (output == LogOutput::PERF_FILE)
                outputFile = perfFd;

            std::string prefix;
            switch (level)
            {
                case LogLevel::LOG_INFO:
                    prefix = "[INFO] ";
                    break;
                case LogLevel::LOG_WARNING:
                    prefix = "[WARNING] ";
                    break;
                case LogLevel::LOG_ERROR:
                    prefix = "[ERROR] ";
                    break;
                case LogLevel::LOG_DEBUG:
                    prefix = "[DEBUG] ";
                    break;
            }

            if (output == LogOutput::CONSOLE || output == LogOutput::FILE)
                std::cout << prefix << message << std::endl;

            #if DEBUG
                if (outputFile)
                {
                    fprintf(outputFile, "%s\n", (prefix + message).c_str());
                    fflush(outputFile);
                }
            #endif
        }
    };

} // namespace engine::logger

#ifdef SERVER_MODE // Server mode logging macros

#define LOG_INFO(msg)    engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_INFO, engine::logger::LogOutput::CONSOLE)
#define LOG_WARNING(msg) engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_WARNING, engine::logger::LogOutput::CONSOLE)
#define LOG_ERROR(msg)   engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_ERROR, engine::logger::LogOutput::CONSOLE)
#define LOG_DEBUG(msg)   engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_DEBUG, engine::logger::LogOutput::CONSOLE)

#define LOG_INFO_TO_FILE(msg)    engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_INFO, engine::logger::LogOutput::FILE)
#define LOG_WARNING_TO_FILE(msg) engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_WARNING, engine::logger::LogOutput::FILE)
#define LOG_ERROR_TO_FILE(msg)   engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_ERROR, engine::logger::LogOutput::FILE)
#define LOG_DEBUG_TO_FILE(msg)   engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_DEBUG, engine::logger::LogOutput::FILE)

#define LOG_INFO_TO_PERF_FILE(msg)    engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_INFO, engine::logger::LogOutput::PERF_FILE)
#define LOG_WARNING_TO_PERF_FILE(msg) engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_WARNING, engine::logger::LogOutput::PERF_FILE)
#define LOG_ERROR_TO_PERF_FILE(msg)   engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_ERROR, engine::logger::LogOutput::PERF_FILE)
#define LOG_DEBUG_TO_PERF_FILE(msg)   engine::logger::Logger::getServerLogger().log(msg, engine::logger::LogLevel::LOG_DEBUG, engine::logger::LogOutput::PERF_FILE)

#else // Client mode logging macros

#define LOG_INFO(msg)    engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_INFO, engine::logger::LogOutput::CONSOLE)
#define LOG_WARNING(msg) engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_WARNING, engine::logger::LogOutput::CONSOLE)
#define LOG_ERROR(msg)   engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_ERROR, engine::logger::LogOutput::CONSOLE)
#define LOG_DEBUG(msg)   engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_DEBUG, engine::logger::LogOutput::CONSOLE)

#define LOG_INFO_TO_FILE(msg)    engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_INFO, engine::logger::LogOutput::FILE)
#define LOG_WARNING_TO_FILE(msg) engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_WARNING, engine::logger::LogOutput::FILE)
#define LOG_ERROR_TO_FILE(msg)   engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_ERROR, engine::logger::LogOutput::FILE)
#define LOG_DEBUG_TO_FILE(msg)   engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_DEBUG, engine::logger::LogOutput::FILE)

#define LOG_INFO_TO_PERF_FILE(msg)    engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_INFO, engine::logger::LogOutput::PERF_FILE)
#define LOG_WARNING_TO_PERF_FILE(msg) engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_WARNING, engine::logger::LogOutput::PERF_FILE)
#define LOG_ERROR_TO_PERF_FILE(msg)   engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_ERROR, engine::logger::LogOutput::PERF_FILE)
#define LOG_DEBUG_TO_PERF_FILE(msg)   engine::logger::Logger::getClientLogger().log(msg, engine::logger::LogLevel::LOG_DEBUG, engine::logger::LogOutput::PERF_FILE)

#endif