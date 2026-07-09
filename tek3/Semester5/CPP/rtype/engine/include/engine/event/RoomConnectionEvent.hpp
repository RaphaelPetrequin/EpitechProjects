/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RoomConnectionEvent
*/

#pragma once

#include <string>

namespace engine::event
{
    /**
     * Event structure for room connection
     */
    struct RoomConnectionEvent
    {
        std::string ipAddress;        // IP address of the room server
        std::string privateIpAddress; // Private IP address of the room server
        int         port;             // Port number of the room server

        RoomConnectionEvent(const std::string& ip, std::string privateIp, int portNumber)
            : ipAddress(ip), privateIpAddress(privateIp), port(portNumber)
        { }
    };
} // namespace engine::event