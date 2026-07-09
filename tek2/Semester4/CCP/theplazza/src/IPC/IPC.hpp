/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** IPC
*/

#pragma once

#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <optional>
#include <fcntl.h>
#include <errno.h>
#include <string>

#include "Type.hpp"

namespace Plazza
{
    class PipeIPC
    {
        private:
            int _readFd = -1;
            int _writeFd = -1;

        public:
            PipeIPC(const std::string& readPath, const std::string& writePath)
            {
                _readFd = open(readPath.c_str(), O_RDONLY | O_NONBLOCK | O_TRUNC);
                _writeFd = open(writePath.c_str(), O_WRONLY | O_TRUNC);
                if (_readFd < 0 || _writeFd < 0)
                {
                    throw std::runtime_error("Failed to open named pipe: " + std::string(std::strerror(errno)));
                }
            }

            std::optional<std::string> tryReadMessage()
            {
                char buffer[1024];
                ssize_t bytesRead = read(_readFd, buffer, sizeof(buffer) - 1);
                if (bytesRead > 0)
                {
                    buffer[bytesRead] = '\0';
                    return std::string(buffer);
                }
                return std::nullopt;
            }

            int getWriteFd() const { return _writeFd; }
            int getReadFd() const { return _readFd; }

            PipeIPC& operator<<(const Type::Message& msg)
            {
                // Write type
                if (write(_writeFd, &msg.type, sizeof(msg.type)) != sizeof(msg.type))
                {
                    throw std::runtime_error("PipeIPC: failed to write type");
                }

                if (msg.type == 'M')
                {
                    uint32_t len = static_cast<uint32_t>(msg.content.size());
                    if (write(_writeFd, &len, sizeof(len)) != sizeof(len))
                    {
                        throw std::runtime_error("PipeIPC: failed to write content length");
                    }
                    if (write(_writeFd, msg.content.data(), len) != static_cast<ssize_t>(len))
                    {
                        throw std::runtime_error("PipeIPC: failed to write content");
                    }
                }
                else if (msg.type == 'P')
                {
                    if (write(_writeFd, &msg.ePizza, sizeof(msg.ePizza)) != sizeof(msg.ePizza))
                    {
                        throw std::runtime_error("PipeIPC: failed to write EncodedPizza");
                    }
                }

                return *this;
            }

            PipeIPC& operator>>(Type::Message& msg)
            {
                msg = {}; // Reset the message

                // Read type
                ssize_t bytesRead = read(_readFd, &msg.type, sizeof(msg.type));
                if (bytesRead == 0) throw std::runtime_error("PipeIPC read EOF");
                if (bytesRead != sizeof(msg.type)) throw std::runtime_error("PipeIPC: failed to read type");

                if (msg.type == 'M')
                {
                    uint32_t len = 0;
                    if (read(_readFd, &len, sizeof(len)) != sizeof(len))
                        throw std::runtime_error("PipeIPC: failed to read content length");

                    msg.content.resize(len);
                    if (read(_readFd, msg.content.data(), len) != static_cast<ssize_t>(len))
                        throw std::runtime_error("PipeIPC: failed to read content");
                }
                else if (msg.type == 'P')
                {
                    if (read(_readFd, &msg.ePizza, sizeof(msg.ePizza)) != sizeof(msg.ePizza))
                        throw std::runtime_error("PipeIPC: failed to read EncodedPizza");
                }
                else
                {
                    throw std::runtime_error("PipeIPC: unknown message type");
                }

                return *this;
            }
    };
}
