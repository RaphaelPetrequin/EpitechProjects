/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AzureAPI
*/

#pragma once

#include "APIClient.hpp"
#include "AzureServerClass.hpp"

#include <curl/curl.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

#ifdef _WIN32
    #include <winsock2.h> // MUST be included before windows.h
    
    #include <Windows.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "Ws2_32.lib")
#else
    #include <unistd.h>
#endif

namespace network::azure
{
    class AzureAPI
    {
      public:
        AzureAPI() = default;

        ~AzureAPI() = default;

        /**
         * Fetch the list of game servers from Azure backend
         * @return Vector of AzureServerClass instances
         */
        std::vector<AzureServerClass> fetchServers()
        {
            std::vector<AzureServerClass> servers;
            std::string                   myself = getCurrentUser();
            try
            {
                nlohmann::json response = apiClient.get(baseUrl + "server/list", {"user_name:" + myself});

                for (const auto& item : response)
                {
                    AzureServerClass server(item);
                    servers.push_back(server);
                }
            }
            catch (const std::exception& e)
            {
                std::cerr << "Error fetching servers: " << e.what() << std::endl;
            }
            return servers;
        }

        /**
         * Get the current system user name
         * @return User name as a string
         */
        std::string getCurrentUser()
        {
            #ifdef _WIN32
                char  username[256];
                DWORD size = sizeof(username);
                if (GetUserNameA(username, &size))
                    return std::string(username);
                else
                    return "unknown";
            #else
                const char* user = getlogin();
                return user ? std::string(user) : "unknown";
            #endif
        }

        /**
         * Register a server to Azure backend
         * @param server AzureServerClass instance representing the server to register
         */
        bool registerServer(const AzureServerClass& server)
        {
            try
            {
                nlohmann::json payload = server.toJson();
                std::string    body    = payload.dump();
                apiClient.post(baseUrl + "server/register", body, {"Content-Type: application/json"});
                return true;
            }
            catch (const std::exception& e)
            {
                std::cerr << "Error registering server: " << e.what() << std::endl;
                return false;
            }
        }

        /**
         * Remove a server from Azure backend
         * @param server AzureServerClass instance representing the server to remove
         */
        bool removeServer(const AzureServerClass& server)
        {
            try
            {
                nlohmann::json payload = server.toJson();
                std::string    body    = payload.dump();
                apiClient.post(baseUrl + "server/delete", body, {"Content-Type: application/json"});
                return true;
            }
            catch (const std::exception& e)
            {
                std::cerr << "Error deleting server: " << e.what() << std::endl;
                return false;
            }
        }

        /**
         * Get the public IP address of the machine
         * @return Public IP as a string
         */
        std::string getPublicIP()
        {
            try
            {
                nlohmann::json response = apiClient.get("https://api.ipify.org?format=json");
                return response.value("ip", "<unknown>");
            }
            catch (const std::exception& e)
            {
                std::cerr << "Error fetching public IP: " << e.what() << std::endl;
                return "<unknown>";
            }
        }

        /**
         * Get the local IP address of the machine
         * @return Local IP as a string
         */
        std::string getLocalIP()
        {
            #ifndef _WIN32
                system("ip route get 1 | awk '{print $7; exit;}' > /tmp/local_ip.txt");
                FILE* file = std::fopen("/tmp/local_ip.txt", "r");
                if (!file)
                {
                    std::cerr << "Error opening local IP file" << std::endl;
                    return "<unknown>";
                }
                char buffer[64];
                if (std::fgets(buffer, sizeof(buffer), file) != nullptr)
                {
                    std::fclose(file);
                    std::string ip(buffer);
                    ip.erase(ip.find_last_not_of(" \n\r\t") + 1);
                    return ip;
                }
                else
                {
                    std::fclose(file);
                    std::cerr << "Error reading local IP" << std::endl;
                    return "<unknown>";
                }
            #else
                WSADATA wsaData;
                if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
                {
                    std::cerr << "WSAStartup failed" << std::endl;
                    return "<unknown>";
                }

                const char* remote_ip   = "8.8.8.8"; // Random public IP
                int         remote_port = 53;        // DNS port

                SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);
                if (sock == INVALID_SOCKET)
                {
                    std::cerr << "Socket creation failed" << std::endl;
                    WSACleanup();
                    return "<unknown>";
                }

                sockaddr_in remote_addr{};
                remote_addr.sin_family = AF_INET;
                remote_addr.sin_port   = htons(remote_port);
                inet_pton(AF_INET, remote_ip, &remote_addr.sin_addr);

                if (connect(sock, (sockaddr*) &remote_addr, sizeof(remote_addr)) == SOCKET_ERROR)
                {
                    std::cerr << "Connect failed" << std::endl;
                    closesocket(sock);
                    WSACleanup();
                    return "<unknown>";
                }

                sockaddr_in local_addr{};
                int         addr_len = sizeof(local_addr);
                if (getsockname(sock, (sockaddr*) &local_addr, &addr_len) == SOCKET_ERROR)
                {
                    std::cerr << "getsockname failed" << std::endl;
                    closesocket(sock);
                    WSACleanup();
                    return "<unknown>";
                }

                char local_ip[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &local_addr.sin_addr, local_ip, sizeof(local_ip));

                closesocket(sock);
                WSACleanup();

                return std::string(local_ip);
            #endif
        }

      private:
        network::azure::ApiClient apiClient;
        const std::string         baseUrl = "https://serverknownfunctionapp-g5c7bqfsa9dydyfm.francecentral-01.azurewebsites.net/api/";
    };
} // namespace network::azure