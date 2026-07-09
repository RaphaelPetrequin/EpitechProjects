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
#include <vector>

namespace game::events
{
    struct AccessibilityConfigChangedEvent;
}

namespace settings
  // Panel dimensions
  #define PANEL_X 600
  #define PANEL_Y 200
  #define PANEL_W 720
  #define PANEL_H 680

  // Offsets Y
  #define OFFSET_MUSIC_Y         100
  #define OFFSET_SFX_Y           170
  #define OFFSET_FONT_Y          240
  #define OFFSET_CONTROLS_Y      320
  #define OFFSET_LANG_Y          400
  #define OFFSET_ACCESSIBILITY_Y 480
  #define OFFSET_RESET_Y         450  // Reset button above Back button on right side
  #define OFFSET_BACK_Y          510  // panelH - 140 = 680 - 140 = 540
  #define OFFSET_EXIT_Y          570  // panelH - 80 = 680 - 80 = 600

  // Common sizes
  #define SLIDER_X   650  // panelX + 50 = 600 + 50 = 650
  #define SLIDER_W   400
  #define SLIDER_H   30

  #define SLIDER_HIGHLIGHT_X 850  // panelX + 250 = 600 + 250 = 850
  #define SLIDER_HIGHLIGHT_W 410
  #define SLIDER_HIGHLIGHT_H 40

  #define BUTTON_X   650  // panelX + 50 = 600 + 50 = 650
  #define BUTTON_W   300
  #define BUTTON_H   60

  #define BUTTON_HIGHLIGHT_X 800  // panelX + 200 = 600 + 200 = 800
  #define BUTTON_HIGHLIGHT_W 300
  #define BUTTON_HIGHLIGHT_H 60

  // Back/Exit button positions
  #define BACK_BTN_X 1070 // panelX + panelW - 250 = 600 + 720 - 250 = 1070
  #define BACK_BTN_W 200
  #define BACK_BTN_H 50
  #define BACK_BTN_HIGHLIGHT_X 1170 // panelX + panelW - 150 = 600 + 720 - 150 = 1170

{

    class Settings : public game::scene::SceneGUI
    {
      public:
        Settings(renderer::IRenderer& renderer, SwitchSceneFunction switchScene = nullptr);
        ~Settings() = default;

        void update(float dt, const game::core::InputState& in) override;
        void render() override;
        void startScene();

      private:
        // UI state now managed by ConfigLoader
        // Navigation
        int  selectedMenuIndex = 0;
        bool enterWasPressed = false;
        bool upWasPressed = false;
        bool downWasPressed = false;
        bool leftWasPressed = false;
        bool rightWasPressed = false;
        bool escapeWasPressed = false;
        bool justReturnedToScene = true;
        bool needsReinitialization = false;
        bool sceneWasRendered = false;  // Track if render was called this frame

        // Config
        game::config::ConfigLoader config;

        // Accessibility config cache
        bool cachedScreenReaderEnabled = false;
        bool cachedIsFrench = false;

        // Helpers moved from ClassicMode
        void resetToDefaults();
        int  getMenuItemCount();
        void handleMenuItemActivation(int itemIndex);
        void handleSliderAdjustment(int itemIndex, bool increase);

        // Methods for accessibility config management
        void loadAccessibilityConfig();
        void onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event);
    };

} // namespace settings
