/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** MapUtils
*/

#pragma once

#include <string>
#include <unordered_map>

namespace utils
{
    class MapUtils
    {
        public:
            template<typename T>
            static T getValueOrDefault(const std::unordered_map<std::string, T> &map, const std::string &key, const T &defaultValue)
            {
                auto it = map.find(key);
                if (it != map.end())
                {
                    return it->second;
                }

                return defaultValue;
            }
    };
}