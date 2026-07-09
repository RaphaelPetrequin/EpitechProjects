/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Menu
*/

#pragma once

#include "../ScenesEnum.hpp"
#include "game/scene/SceneGUI.hpp"
#include "config/ConfigLoader.hpp"

#include <functional>
#include <string>

namespace game::events
{
    struct AccessibilityConfigChangedEvent;
}

namespace menu
{
    class Menu : public game::scene::SceneGUI
    {
      public:
        using GameStartedFunction = std::function<bool()>;

        Menu(renderer::IRenderer& renderer, SwitchSceneFunction switchScene = nullptr, GameStartedFunction gameStarted = nullptr);
        ~Menu() = default;

        void update(float dt, const game::core::InputState& in) override;
        void render() override;
        void startScene();

      private:
        // UI state similar to settings navigation
        int                 selectedItem    = 0; // 0: Back to game, 1: Settings, 2: Exit game
        bool                upWasPressed    = false;
        bool                downWasPressed  = false;
        bool                enterWasPressed = false;
        GameStartedFunction _gameStarted;

        // Accessibility config cache
        bool cachedScreenReaderEnabled = false;
        bool cachedIsFrench = false;

        // Methods for accessibility config management
        void loadAccessibilityConfig();
        void onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event);
    };

} // namespace menu
