/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Accessibility
*/

#pragma once
#include "../ScenesEnum.hpp"
#include "game/scene/SceneGUI.hpp"
#include "game/keybindings/KeyBindingsManager.hpp"
#include "config/ConfigLoader.hpp"
#include "events/AccessibilityConfigChangedEvent.hpp"
#include "engine/eventBus/EventBusManager.hpp"

#include <map>
#include <string>

namespace accessibility
{
  // Panel dimensions (keep consistent with Settings/Controls)
  #define ACCESS_PANEL_X 600
  #define ACCESS_PANEL_Y 200
  #define ACCESS_PANEL_W 720
  #define ACCESS_PANEL_H 680

  // Selector / control offsets
  #define ACCESS_SELECTOR_Y_OFFSET 100
  #define ACCESS_SELECTOR_LEFT_X (ACCESS_PANEL_X + 50)
  #define ACCESS_SELECTOR_TEXT_X (ACCESS_PANEL_X + 120)
  #define ACCESS_SELECTOR_RIGHT_X (ACCESS_PANEL_X + 450)
  #define ACCESS_SELECTOR_BTN_W 50
  #define ACCESS_SELECTOR_BTN_H 50

  // Switches & labels
  #define ACCESS_SWITCH_LABEL_X (ACCESS_PANEL_X + 50)
  #define ACCESS_SWITCH_BTN_X (ACCESS_PANEL_X + 400)
  #define ACCESS_SWITCH_BTN_W 100
  #define ACCESS_SWITCH_BTN_H 40

  // Reader button
  #define ACCESS_READER_BTN_X (ACCESS_PANEL_X + 50)
  #define ACCESS_READER_BTN_W 300
  #define ACCESS_READER_BTN_H 60

  // Back button positions
  #define ACCESS_BACK_BTN_X (ACCESS_PANEL_X + ACCESS_PANEL_W - 250)
  #define ACCESS_BACK_BTN_W 200
  #define ACCESS_BACK_BTN_H 50
  #define ACCESS_BACK_BTN_HIGHLIGHT_X (ACCESS_PANEL_X + ACCESS_PANEL_W - 150)
  // Vertical offsets for elements
  #define ACCESS_TITLE_Y_OFFSET 30
  #define ACCESS_SELECTOR_TEXT_Y_OFFSET 15
  #define ACCESS_FREEZE_Y_OFFSET 220
  #define ACCESS_BG_Y_OFFSET 310
  #define ACCESS_READER_Y_OFFSET 400
  #define ACCESS_BACK_BTN_Y_OFFSET 140
  #define ACCESS_BACK_BTN_HIGHLIGHT_Y_OFFSET 115
  // Highlight offsets for switches and reader
  #define ACCESS_SWITCH_HIGHLIGHT_X_OFFSET 50
  #define ACCESS_SWITCH_HIGHLIGHT_Y_OFFSET 10
  #define ACCESS_READER_HIGHLIGHT_X_OFFSET (ACCESS_READER_BTN_X + ACCESS_READER_BTN_W/2)
  #define ACCESS_READER_HIGHLIGHT_Y_OFFSET 30

    class Accessibility : public game::scene::SceneGUI
    {
      public:
        Accessibility(renderer::IRenderer& renderer, SwitchSceneFunction switchScene = nullptr);
        ~Accessibility() = default;

        void update(float dt, const game::core::InputState& in) override;
        void render() override;
        void reloadConfig(); // Reload config from file (e.g., after reset)

      private:
        // Config
        game::config::ConfigLoader config;

        // Navigation
        int selectedMenuIndex;
        bool upWasPressed;
        bool downWasPressed;
        bool leftWasPressed;
        bool rightWasPressed;
        bool enterWasPressed;
        bool escapeWasPressed;

        // Colorblind mode options
        std::vector<std::string> ColorblindMode;
        std::vector<std::string> ColorblindModeFR;
        int currentColorblindModeIndex;

        // Settings
        bool freezeEnabled;
        bool removeBackground;
        bool screenReaderEnabled;

        // Scene state tracking
        bool sceneWasRendered = false;
        bool justEnteredScene = false;

        // Helper methods
        int getMenuItemCount();
        void handleMenuItemActivation(int itemIndex);
        void saveAccessibilityConfig();
        void loadAccessibilityConfig();
    };
}