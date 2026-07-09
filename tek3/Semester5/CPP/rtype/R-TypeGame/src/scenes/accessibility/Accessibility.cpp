/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Accessibility
*/

#include "Accessibility.hpp"
#include "config/ConfigLoader.hpp"
#include "game/audio/Audio.hpp"

#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#include <iostream>

namespace accessibility
{
    Accessibility::Accessibility(renderer::IRenderer& renderer, SwitchSceneFunction switchScene)
        : SceneGUI(renderer, switchScene),config("config/accessibility.cfg")
    {
        ColorblindMode = {"None", "Deuteranopia", "Protanopia", "Tritanopia"};
        ColorblindModeFR = {"Aucun", "Deutéranopie", "Protanopie", "Tritanopie"};
        config.load();
        loadAccessibilityConfig();
        R.setColorblindMode(currentColorblindModeIndex);
    }

    void Accessibility::reloadConfig()
    {
        config.load();
        loadAccessibilityConfig();
        R.setColorblindMode(currentColorblindModeIndex);
    }

    void Accessibility::update(float dt, const game::core::InputState& in)
    {
        bool enterCurrentlyPressed = R.isKeyDown(renderer::Key::Enter);
        bool upCurrentlyPressed    = R.isKeyDown(renderer::Key::Up);
        bool downCurrentlyPressed  = R.isKeyDown(renderer::Key::Down);
        bool leftCurrentlyPressed  = R.isKeyDown(renderer::Key::Left);
        bool rightCurrentlyPressed = R.isKeyDown(renderer::Key::Right);
        bool escapeCurrentlyPressed = R.isKeyDown(renderer::Key::Escape);

        // Vertical navigation
        if (upCurrentlyPressed && !upWasPressed)
            selectedMenuIndex = (selectedMenuIndex - 1 + getMenuItemCount()) % getMenuItemCount();
        if (downCurrentlyPressed && !downWasPressed)
            selectedMenuIndex = (selectedMenuIndex + 1) % getMenuItemCount();

        // Horizontal navigation for Colorblind mode selector
        if (selectedMenuIndex == 0)
        {
            if (leftCurrentlyPressed && !leftWasPressed)
            {
                currentColorblindModeIndex = (currentColorblindModeIndex - 1 + (int)ColorblindMode.size()) % (int)ColorblindMode.size();
                saveAccessibilityConfig();
                R.setColorblindMode(currentColorblindModeIndex); // Update renderer colorblind mode
            }
            if (rightCurrentlyPressed && !rightWasPressed)
            {
                currentColorblindModeIndex = (currentColorblindModeIndex + 1) % (int)ColorblindMode.size();
                saveAccessibilityConfig();
                R.setColorblindMode(currentColorblindModeIndex); // Update renderer colorblind mode
            }
        }

        if (enterCurrentlyPressed && !enterWasPressed && !justEnteredScene)
            handleMenuItemActivation(selectedMenuIndex);

        if (justEnteredScene && !enterCurrentlyPressed)
            justEnteredScene = false;

        if (escapeCurrentlyPressed && !escapeWasPressed)
        {
            sceneWasRendered = false;
            if (_switchScene) _switchScene(ScenesEnum::SETTINGS);
        }

        upWasPressed    = upCurrentlyPressed;
        downWasPressed  = downCurrentlyPressed;
        leftWasPressed  = leftCurrentlyPressed;
        rightWasPressed = rightCurrentlyPressed;
        enterWasPressed = enterCurrentlyPressed;
        escapeWasPressed = escapeCurrentlyPressed;
    }

    void Accessibility::render()
    {
        // reload config from file
        if (!sceneWasRendered) {
            reloadConfig();
            sceneWasRendered = true;
            justEnteredScene = true;
        }

        // Background rendering, reload when mode changes
        static renderer::TextureHandle bg{-1};
        static int lastModeIndex = -1;

        // Reload background if mode changed
        if (lastModeIndex != currentColorblindModeIndex)
        {
            if (bg.id >= 0) R.unloadTexture(bg);
            bg = R.loadColorblindTexture("assets/background/menus/bg_settings");
            lastModeIndex = currentColorblindModeIndex;
        }

        if (bg.id >= 0)
            R.drawTexture(bg, 0, 0, 1920, 1080);
        else
            R.drawRect(0, 0, 0, 1920, 1080, 1.0f, 0x000000CC);

        // Panel setup (same style as Settings)
        R.drawRect(ACCESS_PANEL_X, ACCESS_PANEL_Y, 0, ACCESS_PANEL_W, ACCESS_PANEL_H, 1.0f, 0x22222200);
        R.drawRect(ACCESS_PANEL_X, ACCESS_PANEL_Y, 0, ACCESS_PANEL_W, ACCESS_PANEL_H, 1.0f, 0xFFFFFF00);

        // Load game config
        game::config::ConfigLoader gameConfig("config/game.cfg");
        gameConfig.load();
        bool isFrench = gameConfig.getBool("isFrench", false);
        float fontSize = gameConfig.getFloat("fontSize", 15.0f);

        R.drawText(isFrench ? "Accessibilité" : "Accessibility", ACCESS_PANEL_X + 50, ACCESS_PANEL_Y + ACCESS_TITLE_Y_OFFSET, (int)(fontSize * 1.5f), {255, 255, 255, 255});

        // Modes selector
        float selectorY = ACCESS_PANEL_Y + ACCESS_SELECTOR_Y_OFFSET;
        std::string currentMode = isFrench ? ColorblindModeFR[currentColorblindModeIndex] : ColorblindMode[currentColorblindModeIndex];

        // hover mouse over entire selector area
        if (R.isMouseOver(ACCESS_SELECTOR_LEFT_X, selectorY - 10, 500, ACCESS_SELECTOR_BTN_H + 20))
            selectedMenuIndex = 0;

        // Left button
        uint32_t leftArrowColor = (selectedMenuIndex == 0) ? 0x888888FF : 0x444444FF;
        if (R.drawButton(ACCESS_SELECTOR_LEFT_X, selectorY, ACCESS_SELECTOR_BTN_W, ACCESS_SELECTOR_BTN_H, "<", leftArrowColor, 0x666666FF, 0xFFFFFFFF, (int)fontSize))
        {
            currentColorblindModeIndex = (currentColorblindModeIndex - 1 + (int)ColorblindMode.size()) % (int)ColorblindMode.size();
            saveAccessibilityConfig();
            R.setColorblindMode(currentColorblindModeIndex);
        }

        R.drawText(currentMode.c_str(), ACCESS_SELECTOR_TEXT_X, selectorY + ACCESS_SELECTOR_TEXT_Y_OFFSET, (int)fontSize, {255, 255, 255, 255});

        // Right button
        uint32_t rightArrowColor = (selectedMenuIndex == 0) ? 0x888888FF : 0x444444FF;
        if (R.drawButton(ACCESS_SELECTOR_RIGHT_X, selectorY, ACCESS_SELECTOR_BTN_W, ACCESS_SELECTOR_BTN_H, ">", rightArrowColor, 0x666666FF, 0xFFFFFFFF, (int)fontSize))
        {
            currentColorblindModeIndex = (currentColorblindModeIndex + 1) % (int)ColorblindMode.size();
            saveAccessibilityConfig();
            R.setColorblindMode(currentColorblindModeIndex);
        }

        // Label for colorblind mode
        R.drawText(isFrench ? "Mode daltonien:" : "Colorblind mode:", ACCESS_SWITCH_LABEL_X, selectorY - 25, (int)(fontSize * 0.9f), {255, 255, 255, 255});

        // Freeze switch
        float freezeY = ACCESS_PANEL_Y + ACCESS_FREEZE_Y_OFFSET;

        if (R.isMouseOver(ACCESS_SWITCH_BTN_X, freezeY - 1, ACCESS_SWITCH_BTN_W, ACCESS_SWITCH_BTN_H))
            selectedMenuIndex = 1;

        R.drawText(isFrench ? "Figer l'écran" : "Freeze Screen", ACCESS_SWITCH_LABEL_X, freezeY, (int)fontSize, {255, 255, 255, 255});

        uint32_t freezeSwitchColor = freezeEnabled ? 0x00AA00FF : 0x666666FF;
        uint32_t freezeSwitchHover = freezeEnabled ? 0x00FF00FF : 0x888888FF;
        if (R.drawButton(ACCESS_SWITCH_BTN_X, freezeY - 1, ACCESS_SWITCH_BTN_W, ACCESS_SWITCH_BTN_H, freezeEnabled ? "ON" : "OFF", freezeSwitchColor, freezeSwitchHover, 0xFFFFFFFF, (int)fontSize))
        {
            freezeEnabled = !freezeEnabled;
            saveAccessibilityConfig();
        }

        if (selectedMenuIndex == 1)
        {
            R.drawRect(ACCESS_SWITCH_BTN_X + ACCESS_SWITCH_HIGHLIGHT_X_OFFSET, freezeY + 17, 0, ACCESS_SWITCH_BTN_W, ACCESS_SWITCH_BTN_H, 1.0f, 0xFFFFFF22);
        }

        // Remove background switch
        float bgY = ACCESS_PANEL_Y + ACCESS_BG_Y_OFFSET;

        if (R.isMouseOver(ACCESS_SWITCH_BTN_X, bgY - 10, ACCESS_SWITCH_BTN_W, ACCESS_SWITCH_BTN_H))
        {
        selectedMenuIndex = 2;
        }

        R.drawText(isFrench ? "Retirer l'arrière-plan" : "Remove Background", ACCESS_SWITCH_LABEL_X, bgY, (int)fontSize, {255, 255, 255, 255});

        uint32_t bgSwitchColor = removeBackground ? 0x00AA00FF : 0x666666FF;
        uint32_t bgSwitchHover = removeBackground ? 0x00FF00FF : 0x888888FF;
        if (R.drawButton(ACCESS_SWITCH_BTN_X, bgY - 10, ACCESS_SWITCH_BTN_W, ACCESS_SWITCH_BTN_H, removeBackground ? "ON" : "OFF", bgSwitchColor, bgSwitchHover, 0xFFFFFFFF, (int)fontSize))
        {
            removeBackground = !removeBackground;
            saveAccessibilityConfig();
        }
        if (selectedMenuIndex == 2)
        {
            R.drawRect(ACCESS_SWITCH_BTN_X + ACCESS_SWITCH_HIGHLIGHT_X_OFFSET, bgY + ACCESS_SWITCH_HIGHLIGHT_Y_OFFSET, 0, ACCESS_SWITCH_BTN_W, ACCESS_SWITCH_BTN_H, 1.0f, 0xFFFFFF22);
        }

        // Screen reader button
        float readerY = ACCESS_PANEL_Y + ACCESS_READER_Y_OFFSET;

        if (R.isMouseOver(ACCESS_READER_BTN_X, readerY, ACCESS_READER_BTN_W, ACCESS_READER_BTN_H))
        {
            selectedMenuIndex = 3;
        }

        uint32_t readerButtonColor = (selectedMenuIndex == 3) ? 0x555555FF : 0x333333FF;
        uint32_t readerHoverColor = (selectedMenuIndex == 3) ? 0x888888FF : 0x666666FF;
        if (R.drawButton(ACCESS_READER_BTN_X, readerY, ACCESS_READER_BTN_W, ACCESS_READER_BTN_H, isFrench ? "Lecteur d'écran" : "Screen Reader", readerButtonColor, readerHoverColor, 0xFFFFFFFF, (int)fontSize))
        {
            screenReaderEnabled = !screenReaderEnabled;
            saveAccessibilityConfig();
        }

        if (selectedMenuIndex == 3)
        {
            R.drawRect(ACCESS_READER_HIGHLIGHT_X_OFFSET, readerY + ACCESS_READER_HIGHLIGHT_Y_OFFSET, 0, ACCESS_READER_BTN_W, ACCESS_READER_BTN_H, 1.0f, 0xFFFFFF22);
        }

        // Back button
        int backButtonIndex = 4;

        if (R.isMouseOver(ACCESS_BACK_BTN_X, ACCESS_PANEL_Y + ACCESS_PANEL_H - ACCESS_BACK_BTN_Y_OFFSET, ACCESS_BACK_BTN_W, ACCESS_BACK_BTN_H))
        {
            selectedMenuIndex = backButtonIndex;
        }

        uint32_t backButtonColor = (selectedMenuIndex == backButtonIndex) ? 0x888888FF : 0x444444FF;
        uint32_t backHoverColor = (selectedMenuIndex == backButtonIndex) ? 0xAAAAAAFF : 0x666666FF;
        if (R.drawButton(ACCESS_BACK_BTN_X, ACCESS_PANEL_Y + ACCESS_PANEL_H - ACCESS_BACK_BTN_Y_OFFSET, ACCESS_BACK_BTN_W, ACCESS_BACK_BTN_H, isFrench ? "Retour" : "Back", backButtonColor, backHoverColor, 0xFFFFFFFF, (int)fontSize))
        {
            sceneWasRendered = false;
            if (_switchScene) _switchScene(ScenesEnum::SETTINGS);
        }

        if (selectedMenuIndex == backButtonIndex)
        {
            R.drawRect(ACCESS_BACK_BTN_HIGHLIGHT_X, ACCESS_PANEL_Y + ACCESS_PANEL_H - ACCESS_BACK_BTN_HIGHLIGHT_Y_OFFSET, 0, ACCESS_BACK_BTN_W, ACCESS_BACK_BTN_H, 1.0f, 0xFFFFFF22);
        }

        // screen reader audio
        static int lastSpokenIndex = -1;
        if (screenReaderEnabled && selectedMenuIndex != lastSpokenIndex)
        {
            std::string soundKey;

            switch (selectedMenuIndex) {
                case 0:
                    soundKey = isFrench ? "modedaltonien" : "colorblindmode";
                    break;
                case 1:
                    soundKey = isFrench ? "figerlecran" : "freezescreen";
                    break;
                case 2:
                    soundKey = isFrench ? "retirerbg" : "removebg";
                    break;
                case 3:
                    soundKey = isFrench ? "lecteurecran" : "screenreader";
                    break;
                case 4:
                    soundKey = isFrench ? "retour" : "back";
                    break;
            }
            game::audio::playScreenReaderSound(soundKey);
            lastSpokenIndex = selectedMenuIndex;
        }
    }

    int Accessibility::getMenuItemCount()
    {
        return 5; // Colorblind mode selector + 2 toggles + Screen Reader button + Back button
    }

    void Accessibility::handleMenuItemActivation(int itemIndex)
    {
        if (itemIndex == 0)
        {
            // Colorblind mode - handled by horizontal navigation
            return;
        }
        else if (itemIndex == 1)
        {
            // Toggle freeze
            freezeEnabled = !freezeEnabled;
            saveAccessibilityConfig();
        }
        else if (itemIndex == 2)
        {
            // Toggle background
            removeBackground = !removeBackground;
            saveAccessibilityConfig();
        }
        else if (itemIndex == 3)
        {
            // Toggle screen reader
            screenReaderEnabled = !screenReaderEnabled;
            saveAccessibilityConfig();
        }
        else if (itemIndex == 4)
        {
            // Back button
            sceneWasRendered = false; // Reset so we reload config when returning
            if (_switchScene) _switchScene(ScenesEnum::SETTINGS);
        }
    }

    void Accessibility::saveAccessibilityConfig()
    {
        config.setInt("ColorblindModeIndex", currentColorblindModeIndex);
        config.setBool("freezeEnabled", freezeEnabled);
        config.setBool("removeBackground", removeBackground);
        config.setBool("screenReaderEnabled", screenReaderEnabled);
        config.save();

        try {
            game::config::ConfigLoader gameCfg("config/game.cfg");
            gameCfg.load();
            gameCfg.setBool("screenReaderEnabled", screenReaderEnabled);
            gameCfg.save();
        } catch (...) {
            // continue
        }

        // Publish event to notify all active scenes of the config change
        auto globalBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::GLOBAL_EVENT_BUS);
        globalBus->publish(
            game::events::AccessibilityConfigChangedEvent(
                currentColorblindModeIndex,
                removeBackground,
                freezeEnabled
            )
        );
    }

    void Accessibility::loadAccessibilityConfig()
    {
        config.load();
        currentColorblindModeIndex = config.getInt("ColorblindModeIndex", 0);
        freezeEnabled = config.getBool("freezeEnabled", false);
        removeBackground = config.getBool("removeBackground", false);
        screenReaderEnabled = config.getBool("screenReaderEnabled", false);
    }
}