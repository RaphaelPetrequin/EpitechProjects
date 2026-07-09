/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConfigLoader
*/

#include "config/ConfigLoader.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <type_traits>
#include <variant>

namespace game
{
    namespace config
    {

        ConfigLoader::ConfigLoader(const std::string& file)
            : filePath(file)
        { }

        namespace
        {
            inline void trimInPlace(std::string& str)
            {
                const auto first = str.find_first_not_of(" \t");
                if (first == std::string::npos)
                {
                    str.clear();
                    return;
                }
                const auto last = str.find_last_not_of(" \t");
                str             = str.substr(first, last - first + 1);
            }
        } // namespace

        bool ConfigLoader::load()
        {
            std::ifstream file(filePath);
            if (!file.is_open())
            {
                std::cerr << "Warning: Could not open config file: " << filePath << std::endl;
                return false;
            }

            configData.clear();
            std::string line;

            while (std::getline(file, line))
            {
                trimInPlace(line);

                // Skip empty lines and comments
                if (line.empty() || line[0] == '#')
                {
                    continue;
                }

                size_t equalPos = line.find('=');
                if (equalPos == std::string::npos)
                {
                    continue; // Skip malformed lines
                }

                std::string key      = line.substr(0, equalPos);
                std::string valueStr = line.substr(equalPos + 1);

                // Trim whitespace
                trimInPlace(key);
                trimInPlace(valueStr);

                // Auto-detect type and store
                if (valueStr == "true" || valueStr == "false")
                {
                    configData[key] = (valueStr == "true");
                }
                else if (valueStr.find('.') != std::string::npos)
                {
                    try
                    {
                        float floatVal  = std::stof(valueStr);
                        configData[key] = floatVal;
                    }
                    catch (...)
                    {
                        configData[key] = valueStr; // Fallback to string
                    }
                }
                else
                {
                    try
                    {
                        int intVal      = std::stoi(valueStr);
                        configData[key] = intVal;
                    }
                    catch (...)
                    {
                        configData[key] = valueStr; // Fallback to string
                    }
                }
            }

            file.close();
            return true;
        }

        bool ConfigLoader::save() const
        {
            std::ofstream file(filePath);
            if (!file.is_open())
            {
                std::cerr << "Error: Could not write to config file: " << filePath << std::endl;
                return false;
            }

            for (const auto& [key, value] : configData)
            {
                file << key << "=";

                std::visit([&file](const auto& val) {
                    using T = std::decay_t<decltype(val)>;
                    if constexpr (std::is_same_v<T, bool>)
                    {
                        file << (val ? "true" : "false");
                    }
                    else
                    {
                        file << val;
                    }
                },
                           value);

                file << "\n";
            }

            file.close();
            return true;
        }

        std::string ConfigLoader::getString(const std::string& key, const std::string& defaultValue) const
        {
            auto it = configData.find(key);
            if (it != configData.end())
            {
                if (std::holds_alternative<std::string>(it->second))
                {
                    return std::get<std::string>(it->second);
                }
            }
            return defaultValue;
        }

        int ConfigLoader::getInt(const std::string& key, int defaultValue) const
        {
            auto it = configData.find(key);
            if (it != configData.end())
            {
                if (std::holds_alternative<int>(it->second))
                {
                    return std::get<int>(it->second);
                }
            }
            return defaultValue;
        }

        float ConfigLoader::getFloat(const std::string& key, float defaultValue) const
        {
            auto it = configData.find(key);
            if (it != configData.end())
            {
                if (std::holds_alternative<float>(it->second))
                {
                    return std::get<float>(it->second);
                }
            }
            return defaultValue;
        }

        bool ConfigLoader::getBool(const std::string& key, bool defaultValue) const
        {
            auto it = configData.find(key);
            if (it != configData.end())
            {
                if (std::holds_alternative<bool>(it->second))
                {
                    return std::get<bool>(it->second);
                }
            }
            return defaultValue;
        }

        // Typed setters
        void ConfigLoader::setString(const std::string& key, const std::string& value)
        {
            configData[key] = value;
        }

        void ConfigLoader::setInt(const std::string& key, int value)
        {
            configData[key] = value;
        }

        void ConfigLoader::setFloat(const std::string& key, float value)
        {
            configData[key] = value;
        }

        void ConfigLoader::setBool(const std::string& key, bool value)
        {
            configData[key] = value;
        }

        // Utility helpers
        bool ConfigLoader::hasKey(const std::string& key) const
        {
            return configData.find(key) != configData.end();
        }

        void ConfigLoader::removeKey(const std::string& key)
        {
            configData.erase(key);
        }

        std::vector<std::string> ConfigLoader::getAllKeys() const
        {
            std::vector<std::string> keys;
            for (const auto& [key, _] : configData)
            {
                keys.push_back(key);
            }
            return keys;
        }

        // Specialized methods for keybindings
        void ConfigLoader::setKeyBinding(const std::string& action, const std::string& keyName)
        {
            setString("keybind_" + action, keyName);
        }

        std::string ConfigLoader::getKeyBinding(const std::string& action, const std::string& defaultKey) const
        {
            return getString("keybind_" + action, defaultKey);
        }

        std::unordered_map<std::string, std::string> ConfigLoader::getAllKeyBindings() const
        {
            std::unordered_map<std::string, std::string> bindings;
            for (const auto& [key, value] : configData)
            {
                if (key.rfind("keybind_", 0) == 0)
                {
                    std::string action = key.substr(8);
                    if (const auto* str = std::get_if<std::string>(&value))
                    {
                        bindings[action] = *str;
                    }
                }
            }
            return bindings;
        }

    } // namespace config
} // namespace game
