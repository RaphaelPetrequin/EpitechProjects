/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Game.cpp
*/

#pragma once
#include "../ScenesEnum.hpp"
#include "game/scene/SceneGUI.hpp"
#include "game/keybindings/KeyBindingsManager.hpp"
#include "config/ConfigLoader.hpp"

#include <map>
#include <string>

namespace game::events
{
    struct AccessibilityConfigChangedEvent;
}

namespace controls
{
  // Panel dimensions (follow Settings.hpp style)
  #define CONTROLS_PANEL_X 400
  #define CONTROLS_PANEL_Y 150
  #define CONTROLS_PANEL_W 1120
  #define CONTROLS_PANEL_H 780

  // Offsets Y for controls list and buttons
  #define CONTROLS_START_Y   150
  #define CONTROLS_ITEM_SPACING 80
  #define CONTROLS_BUTTON_H 60

  // Controls area X
  #define CONTROLS_AREA_X (CONTROLS_PANEL_X + (CONTROLS_PANEL_W - 800) / 2)
  #define CONTROLS_AREA_W 800

  // Back button positions
  #define CONTROLS_BACK_BTN_X (CONTROLS_PANEL_X + CONTROLS_PANEL_W - 250)
  #define CONTROLS_BACK_BTN_W 200
  #define CONTROLS_BACK_BTN_H 60
  #define CONTROLS_BACK_BTN_HIGHLIGHT_X (CONTROLS_PANEL_X + CONTROLS_PANEL_W - 150)
  // Vertical offsets
  #define CONTROLS_TITLE_Y_OFFSET 80
  #define CONTROLS_BACK_BTN_Y_OFFSET 145
  #define CONTROLS_BACK_BTN_HIGHLIGHT_Y_OFFSET 115
  #define CONTROLS_HINT_X_OFFSET 100
  #define CONTROLS_HINT_Y_OFFSET 130

    class Controls : public game::scene::SceneGUI
    {
      public:
        Controls(renderer::IRenderer& renderer, SwitchSceneFunction switchScene = nullptr);
        ~Controls() = default;

        void update(float dt, const game::core::InputState& in) override;
        void render() override;
        void startScene();

      private:
        // Navigation
        int  selectedMenuIndex = 0;
        bool enterWasPressed = false;
        bool upWasPressed = false;
        bool downWasPressed = false;
        bool escapeWasPressed = false;

        // Controls settings
        std::string keyBeingRebound = "";
        bool        waitingForKeyRelease = false;
        bool        ignoreNavigationThisFrame = false;
        bool        justEnteredScene = true;
        bool        sceneWasRendered = false;  // Track if render was called
        game::keybindings::KeyBindingsManager& keyManager;

        // Config
        game::config::ConfigLoader config;

        // Accessibility config cache
        bool cachedScreenReaderEnabled = false;
        bool cachedIsFrench = false;

        // Helpers
        int  getMenuItemCount();
        void handleMenuItemActivation(int itemIndex, bool fromKeyboard = false);
        void handleKeyBinding(const game::core::InputState& in);

        // Methods for accessibility config management
        void loadAccessibilityConfig();
        void onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event);
    };

} // namespace controls
