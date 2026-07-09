/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AzureServerClass
*/

#pragma once

#include <ctime>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

namespace network::azure {
    class AzureServerClass {
    public:
        AzureServerClass(std::string name, std::string ip, std::string private_ip, int port, int maxPlayer, int currentPlayer, int difficulty = 2, int mode = 1, time_t lastUpdated = 0)
          : __name(name), __ip(ip), __private_ip(private_ip), __port(port), __maxPlayer(maxPlayer), __currentPlayer(currentPlayer), __difficulty(difficulty), __mode(mode), __lastUpdated(lastUpdated) {}

        AzureServerClass(const nlohmann::json& json)
        {
            __name          = json.value("name", "unknown");
            __ip            = json.value("ip_address", "0.0.0.0");
            __private_ip    = json.value("ip_private", "0.0.0.0");
            __port          = json.value("port", 0);            // number
            __maxPlayer     = json.value("max_players", 0);     // number
            __currentPlayer = json.value("current_players", 0); // number
            __difficulty    = json.value("difficulty", 2);
            __mode          = json.value("mode", 1);

            std::string lastUpdatedStr = json.value("last_updated", "");
            __lastUpdated              = parseTime(lastUpdatedStr); // parse string safely
        }

        std::string getString() const
        {
            return __name + " (" + __ip + ":" + std::to_string(__port) + ") " + "(Private IP: " + __private_ip + ") " + std::to_string(__currentPlayer) + "/" + std::to_string(__maxPlayer) + " Last Updated: " + std::asctime(std::localtime(&__lastUpdated));
        }

        std::string getName() const
        {
            return __name;
        }

        int getMaxPlayer() const
        {
            return __maxPlayer;
        }

        int getCurrentPlayer() const
        {
            return __currentPlayer;
        }

        std::string getIp() const
        {
            return __ip;
        }

        std::string getPrivateIp() const
        {
            return __private_ip;
        }

        int getPort() const
        {
            return __port;
        }

        int getDifficulty() const {
            return __difficulty;
        }

        int getMode() const {
            return __mode;
        }

        nlohmann::json toJson() const {
            nlohmann::json json;
            json["name"]            = __name;
            json["ip_address"]      = __ip;
            json["ip_private"]      = __private_ip;
            json["port"]            = __port;
            json["max_players"]     = __maxPlayer;
            json["current_players"] = __currentPlayer;
            json["difficulty"]      = __difficulty;
            json["mode"]            = __mode;

            char     buffer[20];
            std::tm* tm_info = std::localtime(&__lastUpdated);
            std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
            json["last_updated"] = std::string(buffer);
            std::cout << "Serialized AzureServerClass to JSON: " << json.dump() << std::endl;
            return json;
        }

        ~AzureServerClass() = default;

      private:
        std::string __name;
        std::string __ip;
        std::string __private_ip;
        int __port;
        int __maxPlayer;
        int __currentPlayer;
        int __difficulty;
        int __mode;
        time_t __lastUpdated;

        static time_t parseTime(const std::string& str)
        {
            if (str.empty())
                return 0;

            std::tm tm{};
            int     year, month, day, hour, min, sec;
            if (sscanf(str.c_str(), "%4d-%2d-%2d %2d:%2d:%2d",
                       &year, &month, &day, &hour, &min, &sec) != 6)
            {
                return 0; // fallback if parsing fails
            }

            tm.tm_year = year - 1900;
            tm.tm_mon  = month - 1;
            tm.tm_mday = day;
            tm.tm_hour = hour;
            tm.tm_min  = min;
            tm.tm_sec  = sec;

            return mktime(&tm);
        }
    };
} // namespace network::azure
