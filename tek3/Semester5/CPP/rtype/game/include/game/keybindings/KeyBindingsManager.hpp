/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** KeyBindingsManager
*/

#pragma once

#include "config/ConfigLoader.hpp"
#include "renderer/IRenderer.hpp"

#include <map>
#include <string>

namespace game
{
    namespace keybindings
    {
        struct KeyBinding
        {
            renderer::Key key;
            std::string   displayName;
        };

        class KeyBindingsManager
        {
          public:
            static KeyBindingsManager& getInstance()
            {
                static KeyBindingsManager instance;
                return instance;
            }

            void loadKeyBindings(renderer::IRenderer* renderer = nullptr);
            void saveKeyBindings(renderer::IRenderer* renderer = nullptr);
            void setKeyForAction(const std::string& actionName, renderer::Key key, renderer::IRenderer* renderer = nullptr);
            renderer::Key getKeyForAction(const std::string& actionName) const;
            std::string getActionForKey(renderer::Key key) const;
            const std::map<std::string, KeyBinding>& getAllKeyBindings() const;
            size_t getKeyBindingsCount() const;
            void setKeyForAction(const std::string& actionName, renderer::Key key, const std::string& displayName);
            void resetToDefaults();

            const std::map<std::string, KeyBinding>& getKeyBindings() const
            {
                return _keyBindings;
            }

            std::map<std::string, KeyBinding>& getKeyBindings()
            {
                return _keyBindings;
            }

          private:
            KeyBindingsManager() : _config("config/game.cfg") {
                _keyBindings = {
                    {"Move Up", {renderer::Key::Up, "UP"}},
                    {"Move Down", {renderer::Key::Down, "DOWN"}},
                    {"Move Left", {renderer::Key::Left, "LEFT"}},
                    {"Move Right", {renderer::Key::Right, "RIGHT"}},
                    {"Shoot", {renderer::Key::Space, "SPACE"}},
                };
            }

            ~KeyBindingsManager() = default;

            // Disable copy constructor and assignment
            KeyBindingsManager(const KeyBindingsManager&)            = delete;
            KeyBindingsManager& operator=(const KeyBindingsManager&) = delete;

            std::map<std::string, KeyBinding> _keyBindings;
            game::config::ConfigLoader        _config;
        };
    } // namespace keybindings
} // namespace game