/*
** EPITECH PROJECT, 2024
** gui
** File description:
** NetworkClient.cpp
*/

#include "NetworkClient.hpp"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

/**
 * @brief Constructs a NetworkClient with the specified host and port.
 */
NetworkClient::NetworkClient(const std::string& host, int port)
    : _host(host), _port(port), _sockfd(-1), _running(false) {}

NetworkClient::~NetworkClient()
{
    stop();

    if (_sockfd != -1)
    {
        close(_sockfd);
    }
}

/**
 * @brief Connects to the server at the specified host and port.
 *
 * @return true if the connection was successful, false otherwise.
 */
bool NetworkClient::connectToServer()
{
    _sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (_sockfd < 0)
    {
        std::cerr << "Failed to create socket\n";
        return false;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(_port);

    struct hostent* he = gethostbyname(_host.c_str());
    if (!he) {
        std::cerr << "Invalid address\n";
        close(_sockfd);
        _sockfd = -1;
        return false;
    }
    memcpy(&serverAddr.sin_addr, he->h_addr_list[0], he->h_length);

    if (connect(_sockfd, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0)
    {
        std::cerr << "Failed to connect to server\n";
        close(_sockfd);
        _sockfd = -1;
        return false;
    }

    char buffer[4096] = {0};
    int bytes = recv(_sockfd, buffer, sizeof(buffer) - 1, 0);
    if (bytes <= 0 || std::string(buffer).find("WELCOME") == std::string::npos)
    {
        std::cerr << "[Error receiving welcome message]\n";
        close(_sockfd);
        _sockfd = -1;
        return false;
    }

    std::string auth = "GRAPHIC\n";
    send(_sockfd, auth.c_str(), auth.size(), 0);
    return true;
}

/**
 * @brief Starts receiving messages from the server in a separate thread.
 *
 * @param callback The function to call with each received message.
 */
void NetworkClient::startReceiving(MessageCallback callback)
{
    _callback = callback;
    _running = true;
    _recvThread = std::thread(&NetworkClient::receiveLoop, this);
}


/**
 * @brief Stops the receiving thread and cleans up resources.
 */
void NetworkClient::stop()
{
    _running = false;
    if (_recvThread.joinable())
    {
        _recvThread.join();
    }
}

/**
 * @brief Checks if the client is currently connected to the server.
 *
 * @return true if connected, false otherwise.
 */
bool NetworkClient::isConnected() const
{
    return _sockfd != -1;
}

/**
 * @brief The main loop for receiving messages from the server.
 * Reads data from the socket and processes complete lines.
 */
void NetworkClient::receiveLoop()
{
    char buffer[4096];
    std::string incomplete;
    while (_running)
    {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(_sockfd, &readfds);

        struct timeval tv;
        tv.tv_sec = 0;
        tv.tv_usec = 200000;

        int activity = select(_sockfd + 1, &readfds, nullptr, nullptr, &tv);
        if (activity < 0)
        {
            break;
        }

        if (activity == 0)
        {
            continue;
        }

        if (FD_ISSET(_sockfd, &readfds))
        {
            int bytes = recv(_sockfd, buffer, sizeof(buffer) - 1, 0);
            if (bytes <= 0)
            {
                std::cerr << "[Disconnected from server]\n";
                break;
            }
            incomplete.append(buffer, bytes);
            size_t pos;
            while ((pos = incomplete.find('\n')) != std::string::npos)
            {
                std::string line = incomplete.substr(0, pos);
                incomplete.erase(0, pos + 1);
                if (_callback) _callback(line);
            }
        }
    }
}