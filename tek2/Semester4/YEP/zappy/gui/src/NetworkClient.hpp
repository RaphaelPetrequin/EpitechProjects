#pragma once

#include <string>
#include <thread>
#include <atomic>
#include <functional>
#include <netinet/in.h>
#include <netdb.h>

/**
 * @brief A simple network client class for connecting to a server.
 */
class NetworkClient
{
    public:
        using MessageCallback = std::function<void(const std::string&)>;

        NetworkClient(const std::string& host, int port);
        ~NetworkClient();

        bool connectToServer();
        void startReceiving(MessageCallback callback);
        void stop();
        bool isConnected() const;

    private:
        void receiveLoop();

        std::string _host;
        int _port;
        int _sockfd;
        std::thread _recvThread;
        std::atomic<bool> _running;
        MessageCallback _callback;
};