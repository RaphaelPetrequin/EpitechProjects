#pragma once

#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace game
{
    namespace config
    {

        // Variant type used to store heterogeneous configuration values
        using ConfigValue = std::variant<std::string, int, float, bool>;

        /**
         * ConfigLoader - Generic configuration manager
         * Can load and store different types of configuration values in a unified format
         */
        class ConfigLoader
        {
          private:
            std::unordered_map<std::string, ConfigValue> configData;
            std::string                                  filePath;

          public:
            /**
             * Construct a loader for the given configuration file path.
             * @param file Path to the configuration file on disk
             */
            explicit ConfigLoader(const std::string& file);

            /**
             * Load configuration values from the backing file into memory.
             * @return true when the file was parsed successfully, false otherwise
             */
            bool load();

            /**
             * Persist the current in-memory configuration to the backing file.
             * @return true when the file was written successfully, false otherwise
             */
            bool save() const;

            /**
             * Retrieve a string value.
             * @param key Configuration key to read
             * @param defaultValue Value returned when the key does not exist or holds another type
             * @return String value for the key or the provided default
             */
            std::string getString(const std::string& key, const std::string& defaultValue = "") const;

            /**
             * Retrieve an integer value.
             * @param key Configuration key to read
             * @param defaultValue Value returned when the key does not exist or holds another type
             * @return Integer value for the key or the provided default
             */
            int getInt(const std::string& key, int defaultValue = 0) const;

            /**
             * Retrieve a floating-point value.
             * @param key Configuration key to read
             * @param defaultValue Value returned when the key does not exist or holds another type
             * @return Float value for the key or the provided default
             */
            float getFloat(const std::string& key, float defaultValue = 0.0f) const;

            /**
             * Retrieve a boolean value.
             * @param key Configuration key to read
             * @param defaultValue Value returned when the key does not exist or holds another type
             * @return Boolean value for the key or the provided default
             */
            bool getBool(const std::string& key, bool defaultValue = false) const;

            /**
             * Store a string value for the given key.
             * @param key Configuration key to set
             * @param value Value to store
             */
            void setString(const std::string& key, const std::string& value);

            /**
             * Store an integer value for the given key.
             * @param key Configuration key to set
             * @param value Value to store
             */
            void setInt(const std::string& key, int value);

            /**
             * Store a floating-point value for the given key.
             * @param key Configuration key to set
             * @param value Value to store
             */
            void setFloat(const std::string& key, float value);

            /**
             * Store a boolean value for the given key.
             * @param key Configuration key to set
             * @param value Value to store
             */
            void setBool(const std::string& key, bool value);

            /**
             * Check whether a key exists in the configuration.
             * @param key Configuration key to check
             * @return true if the key exists, false otherwise
             */
            bool hasKey(const std::string& key) const;

            /**
             * Remove a key from the configuration.
             * @param key Configuration key to remove
             */
            void removeKey(const std::string& key);

            /**
             * Retrieve all stored keys.
             * @return Vector containing every key in the configuration
             */
            std::vector<std::string> getAllKeys() const;

            /**
             * Assign a key binding for the given action.
             * @param action Action identifier
             * @param keyName Name of the key to bind
             */
            void setKeyBinding(const std::string& action, const std::string& keyName);

            /**
             * Retrieve a key binding for the given action.
             * @param action Action identifier
             * @param defaultKey Value returned when the binding does not exist
             * @return Bound key name or defaultKey
             */
            std::string getKeyBinding(const std::string& action, const std::string& defaultKey = "") const;

            /**
             * Retrieve every configured key binding.
             * @return Map from action name to bound key name
             */
            std::unordered_map<std::string, std::string> getAllKeyBindings() const;
        };

    } // namespace config
} // namespace game
