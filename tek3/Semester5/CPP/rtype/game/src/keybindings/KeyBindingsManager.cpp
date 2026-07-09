/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** KeyBindingsManager
*/

#include "game/keybindings/KeyBindingsManager.hpp"

namespace game
{
    namespace keybindings
    {
        /**
         * @brief Load keybindings from config file, falling back to defaults if not found
         * @param renderer Optional renderer to convert key names to Key enum
         */
        void KeyBindingsManager::loadKeyBindings(renderer::IRenderer* renderer)
        {
            if (!_config.load())
            {
                // If config file doesn't exist or fails to load, use defaults
                return;
            }

            // Load keybindings from config
            for (auto& [actionName, binding] : _keyBindings)
            {
                std::string keyName = _config.getKeyBinding(actionName, binding.displayName);

                if (renderer)
                {
                    binding.key         = renderer->getKeyFromName(keyName);
                    binding.displayName = keyName;
                }
                else
                {
                    // Fallback: keep default if no renderer provided
                    binding.displayName = keyName;
                }
            }
        }

        /**
         * @brief Save current keybindings to config file
         * @param renderer Optional renderer to convert Key enum to key names
         */
        void KeyBindingsManager::saveKeyBindings(renderer::IRenderer* renderer)
        {
            _config.load();

            // Save all keybindings to config
            for (const auto& [actionName, binding] : _keyBindings)
            {
                std::string keyName = binding.displayName;
                if (renderer)
                {
                    keyName = renderer->getKeyName(binding.key);
                }
                _config.setKeyBinding(actionName, keyName);
            }
            _config.save();
        }

        /**
         * @brief Get the key bound to a specific action
         * @param actionName Name of the action (e.g., "Move Up")
         * @return Corresponding renderer::Key, or -1 if not found
         */
        renderer::Key KeyBindingsManager::getKeyForAction(const std::string& actionName) const
        {
            auto it = _keyBindings.find(actionName);
            return (it != _keyBindings.end()) ? it->second.key : static_cast<renderer::Key>(-1);
        }

        /**
         * @brief Get the action name bound to a specific key
         * @param key The renderer::Key to look up
         * @return Corresponding action name, or an empty string if not found
         */
        std::string KeyBindingsManager::getActionForKey(renderer::Key key) const
        {
            for (const auto& pair : _keyBindings)
            {
                if (pair.second.key == key)
                {
                    return pair.first;
                }
            }
            return "";
        }

        /**
         * @brief Set the key for a specific action, updating both key and display name
         * @param actionName Name of the action (e.g., "Move Up")
         * @param key The new renderer::Key to bind
         * @param displayName The display name for the key (e.g., "W"
         */
        void KeyBindingsManager::setKeyForAction(const std::string& actionName, renderer::Key key, const std::string& displayName)
        {
            auto it = _keyBindings.find(actionName);
            if (it != _keyBindings.end())
            {
                it->second.key         = key;
                it->second.displayName = displayName;
            }
        }

        /**
         * @brief Set the key for a specific action, updating both key and display name using renderer
         * @param actionName Name of the action (e.g., "Move Up")
         * @param key The new renderer::Key to bind
         * @param renderer Optional renderer to convert Key enum to display name
         */
        void KeyBindingsManager::setKeyForAction(const std::string& actionName, renderer::Key key, renderer::IRenderer* renderer)
        {
            auto it = _keyBindings.find(actionName);
            if (it != _keyBindings.end())
            {
                it->second.key = key;
                if (renderer)
                {
                    it->second.displayName = renderer->getKeyName(key);
                }
                // Auto-save when key is changed
                saveKeyBindings(renderer);
            }
        }

        /**
         * @brief Get all current keybindings
         * @return Map of action names to KeyBinding structs
         */
        const std::map<std::string, KeyBinding>& KeyBindingsManager::getAllKeyBindings() const
        {
            return _keyBindings;
        }

        /**
         * @brief Get the total number of keybindings
         * @return Number of keybindings
         */
        size_t KeyBindingsManager::getKeyBindingsCount() const
        {
            return _keyBindings.size();
        }

        /**
         * @brief Reset all keybindings to default values
         */
        void KeyBindingsManager::resetToDefaults()
        {
            _keyBindings = {
                {"Move Up", {renderer::Key::Up, "UP"}},
                {"Move Down", {renderer::Key::Down, "DOWN"}},
                {"Move Left", {renderer::Key::Left, "LEFT"}},
                {"Move Right", {renderer::Key::Right, "RIGHT"}},
                {"Shoot", {renderer::Key::Space, "SPACE"}},
            };
            saveKeyBindings();
        }
    } // namespace keybindings
} // namespace game