
/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Controls
*/

#include "Controls.hpp"
#include "config/ConfigLoader.hpp"
#include "game/audio/Audio.hpp"
#include "events/AccessibilityConfigChangedEvent.hpp"
#include "engine/eventBus/EventBusManager.hpp"

namespace controls
{
    /**
     * Controls constructor: initialize key manager and config loader
     * @param renderer Reference to the renderer
     * @param switchScene Function to switch scenes
     */
    Controls::Controls(renderer::IRenderer& renderer, SwitchSceneFunction switchScene)
        : SceneGUI(renderer, switchScene), keyManager(game::keybindings::KeyBindingsManager::getInstance()),
          config("config/game.cfg")
    {
        config.load();
    }

    /**
     * Start the controls scene: load config and subscribe to EventBus
     */
    void Controls::startScene()
    {
        loadAccessibilityConfig();

        auto globalBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::GLOBAL_EVENT_BUS);
        globalBus->subscribe<game::events::AccessibilityConfigChangedEvent>(
            [this](const game::events::AccessibilityConfigChangedEvent& event) {
                onAccessibilityConfigChanged(event);
            }
        );
    }

    /**
     * Load accessibility configuration once at startup
     */
    void Controls::loadAccessibilityConfig()
    {
        game::config::ConfigLoader accessConfig("config/accessibility.cfg");
        game::config::ConfigLoader gameConfig("config/game.cfg");
        accessConfig.load();
        gameConfig.load();
        cachedScreenReaderEnabled = accessConfig.getBool("screenReaderEnabled", false);
        cachedIsFrench = gameConfig.getBool("isFrench", false);
    }

    /**
     * Handle accessibility configuration change events
     * @param event The accessibility config changed event
     */
    void Controls::onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event)
    {
        // Reload the config when it changes
        loadAccessibilityConfig();
    }

    /**
     * Update controls scene: handle input for navigation and key rebinding
     * @param dt Delta time since last frame
     * @param in Current input state
     */
    void Controls::update(float dt, const game::core::InputState& in)
    {
        bool enterCurrentlyPressed  = R.isKeyDown(renderer::Key::Enter)  || R.isControllerButtonDown(renderer::ControllerButton::ButtonA);
        bool upCurrentlyPressed     = R.isKeyDown(renderer::Key::Up)     || R.getControllerAxisValue(1) < -0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowUp);
        bool downCurrentlyPressed   = R.isKeyDown(renderer::Key::Down)   || R.getControllerAxisValue(1) >  0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowDown);
        bool escapeCurrentlyPressed = R.isKeyDown(renderer::Key::Escape) || R.isControllerButtonDown(renderer::ControllerButton::ButtonB);

        // Handle key binding
        if (!keyBeingRebound.empty())
        {
            handleKeyBinding(in);
            return;
        }

        // Navigation
        if (waitingForKeyRelease)
        {
            handleKeyBinding(in);
        }

        // Only navigate if not waiting for key release
        if (!ignoreNavigationThisFrame)
        {
            if (upCurrentlyPressed && !upWasPressed) {
                selectedMenuIndex = (selectedMenuIndex - 1 + getMenuItemCount()) % getMenuItemCount();
                justEnteredScene = false;
            }
            if (downCurrentlyPressed && !downWasPressed) {
                selectedMenuIndex = (selectedMenuIndex + 1) % getMenuItemCount();
                justEnteredScene = false;
            }
        }
        // Reset the ignore flag for next frame
        ignoreNavigationThisFrame = false;

        // Menu item activation
        if (enterCurrentlyPressed && !enterWasPressed && !justEnteredScene)
            handleMenuItemActivation(selectedMenuIndex, true);

        // Clear the justEnteredScene flag after first update
        if (justEnteredScene && !enterCurrentlyPressed)
            justEnteredScene = false;

        // Back to Settings with Escape
        if (escapeCurrentlyPressed && !escapeWasPressed)
        {
            sceneWasRendered = false;  // Reset so we reinitialize when we come back
            if (_switchScene) _switchScene(ScenesEnum::SETTINGS);
        }

        // Update previous states
        enterWasPressed = enterCurrentlyPressed;
        upWasPressed = upCurrentlyPressed;
        downWasPressed = downCurrentlyPressed;
        escapeWasPressed = escapeCurrentlyPressed;
    }

    /**
     * Get the total number of menu items for navigation
     * @return Number of menu items
     */
    void Controls::render()
    {
        // On first render after returning to this scene, reactivate justEnteredScene
        if (!sceneWasRendered) {
            justEnteredScene = true;
            selectedMenuIndex = 0;
            sceneWasRendered = true;
        }

        bool screenReaderEnabled = cachedScreenReaderEnabled;
        bool isFrenchact = cachedIsFrench;

        static renderer::TextureHandle bg{-1};
        static int lastColorblindMode = -1;
        int currentMode = R.getColorblindMode();

        if (lastColorblindMode != currentMode)
        {
            if (bg.id >= 0) R.unloadTexture(bg);
            bg = R.loadColorblindTexture("assets/background/menus/bg_settings");
            lastColorblindMode = currentMode;
        }

        if (bg.id >= 0)
            R.drawTexture(bg, 0, 0, 1920, 1080);
        else
            R.drawRect(0, 0, 0, 1920, 1080, 1.0f, 0x000000CC);

        R.drawRect(CONTROLS_PANEL_X, CONTROLS_PANEL_Y, 0, CONTROLS_PANEL_W, CONTROLS_PANEL_H, 1.0f, 0x22222200);
        R.drawRect(CONTROLS_PANEL_X, CONTROLS_PANEL_Y, 0, CONTROLS_PANEL_W, CONTROLS_PANEL_H, 1.0f, 0xFFFFFF00);

        R.drawText(config.getBool("isFrench", false) ? "Configuration des Commandes" : "Controls Configuration", CONTROLS_PANEL_X + CONTROLS_PANEL_W/2 - 100, CONTROLS_PANEL_Y + CONTROLS_TITLE_Y_OFFSET, (int)(config.getFloat("fontSize", 15.0f) * 1.5f), {255, 255, 255, 255});

        float controlsX = CONTROLS_AREA_X;
        float controlsY = CONTROLS_PANEL_Y + CONTROLS_START_Y;
        int buttonIndex = 0;

        for (const auto& [actionName, binding] : keyManager.getAllKeyBindings())
        {
            float btnY = controlsY + buttonIndex * CONTROLS_ITEM_SPACING;

            if (R.isMouseOver(controlsX, btnY, CONTROLS_AREA_W, CONTROLS_BUTTON_H))
            {
                selectedMenuIndex = buttonIndex;
            }

            bool isSelected = (selectedMenuIndex == buttonIndex);
            bool isBeingRebound = (keyBeingRebound == actionName);
            uint32_t buttonColor;
            uint32_t hoverColor;

            if (isSelected && isBeingRebound) { buttonColor = 0xFF8800FF; hoverColor = 0xFFAA00FF; }
            else if (isSelected) { buttonColor = 0x555555FF; hoverColor = 0x888888FF; }
            else if (isBeingRebound) { buttonColor = 0xFF6600FF; hoverColor = 0xFF8800FF; }
            else { buttonColor = 0x333333FF; hoverColor = 0x666666FF; }

            std::string translatedActionName = actionName;
            if (config.getBool("isFrench", false))
            {
                if (actionName == "Move Up") translatedActionName = "Haut";
                else if (actionName == "Move Down") translatedActionName = "Bas";
                else if (actionName == "Move Left") translatedActionName = "Gauche";
                else if (actionName == "Move Right") translatedActionName = "Droite";
                else if (actionName == "Shoot") translatedActionName = "Tirer";
            }

            std::string buttonText = translatedActionName + ": " + binding.displayName;
                if (keyBeingRebound == actionName) {
                    buttonText = translatedActionName + ": " + (config.getBool("isFrench", false) ? "Appuyez sur une touche..." : "Press any key...");
                }

            if (R.drawButton(controlsX, controlsY + buttonIndex * CONTROLS_ITEM_SPACING, CONTROLS_AREA_W, CONTROLS_BUTTON_H, buttonText, buttonColor, hoverColor, 0xFFFFFFFF, (int)config.getFloat("fontSize", 15.0f)))
            {
                selectedMenuIndex = buttonIndex;
                if (keyBeingRebound == actionName)
                    keyBeingRebound = "";
                else {
                    keyBeingRebound = actionName;
                    waitingForKeyRelease = true;
                }
            }
            if (isSelected)
            {
                R.drawRect(controlsX + CONTROLS_AREA_W/2, controlsY + buttonIndex * CONTROLS_ITEM_SPACING + CONTROLS_BUTTON_H/2, 0, CONTROLS_AREA_W, CONTROLS_BUTTON_H, 1.0f, 0xFFFFFF22);
            }
            buttonIndex++;
        }

        // Back Button
        int backButtonIndex = static_cast<int>(keyManager.getKeyBindingsCount());

        if (R.isMouseOver(CONTROLS_BACK_BTN_X, CONTROLS_PANEL_Y + CONTROLS_PANEL_H - CONTROLS_BACK_BTN_Y_OFFSET, CONTROLS_BACK_BTN_W, CONTROLS_BACK_BTN_H))
        {
            selectedMenuIndex = backButtonIndex;
        }

        uint32_t backButtonColor = (selectedMenuIndex == backButtonIndex) ? 0x888888FF : 0x444444FF;
        uint32_t backHoverColor = (selectedMenuIndex == backButtonIndex) ? 0xAAAAAAFF : 0x666666FF;
        if (R.drawButton(CONTROLS_BACK_BTN_X, CONTROLS_PANEL_Y + CONTROLS_PANEL_H - CONTROLS_BACK_BTN_Y_OFFSET, CONTROLS_BACK_BTN_W, CONTROLS_BACK_BTN_H, config.getBool("isFrench", false) ? "Retour" : "Back", backButtonColor, backHoverColor, 0xFFFFFFFF, (int)config.getFloat("fontSize", 15.0f)))
        {
            keyBeingRebound.clear();
            waitingForKeyRelease = false;
            sceneWasRendered = false; // Reset so we reinitialize when we come back
            if (_switchScene) _switchScene(ScenesEnum::SETTINGS);
        }
        if (selectedMenuIndex == backButtonIndex)
        {
            R.drawRect(CONTROLS_BACK_BTN_HIGHLIGHT_X, CONTROLS_PANEL_Y + CONTROLS_PANEL_H - CONTROLS_BACK_BTN_HIGHLIGHT_Y_OFFSET, 0, CONTROLS_BACK_BTN_W, CONTROLS_BACK_BTN_H, 1.0f, 0xFFFFFF22);
        }

        R.drawText(config.getBool("isFrench", false) ? "Utilisez les flèches pour naviguer, Entrée pour modifier une touche, Échap pour revenir" : "Use arrows to navigate, Enter to change a key, Escape to go back",
            CONTROLS_PANEL_X + CONTROLS_HINT_X_OFFSET, CONTROLS_PANEL_Y + CONTROLS_PANEL_H - CONTROLS_HINT_Y_OFFSET, (int)config.getFloat("fontSize", 15.0f), {170, 170, 170, 170});

        static int lastSpokenIndex = -1;
        if (screenReaderEnabled && selectedMenuIndex != lastSpokenIndex)
        {
            std::string soundKey;

            switch (selectedMenuIndex) {
                case 0:
                    soundKey = isFrenchact ? "bas" : "movedown";
                    break;
                case 1:
                    soundKey = isFrenchact ? "gauche" : "moveleft";
                    break;
                case 2:
                    soundKey = isFrenchact ? "droite" : "moveright";
                    break;
                case 3:
                    soundKey = isFrenchact ? "haut" : "moveup";
                    break;
                case 4:
                    soundKey = isFrenchact ? "tirer" : "shot";
                    break;
                case 5:
                    soundKey = isFrenchact ? "retour" : "back";
                    break;
            }

            if (!soundKey.empty()) {
                game::audio::playScreenReaderSound(soundKey);
                lastSpokenIndex = selectedMenuIndex;
            }
        }
    }

    // Helpers
    /**
     * Get the total number of menu items for navigation
     * @return Number of menu items
     */
    int Controls::getMenuItemCount()
    {
        return static_cast<int>(keyManager.getKeyBindingsCount()) + 1; // +1 for Back button
    }

    /**
     * Handle activation of menu items based on index
     * @param itemIndex Index of the activated menu item
     * @param fromKeyboard True if activation came from Enter key, false from mouse click
     */
    void Controls::handleMenuItemActivation(int itemIndex, bool fromKeyboard)
    {
        if (itemIndex < (int)keyManager.getKeyBindingsCount())
        {
            const auto& keyBindings = keyManager.getAllKeyBindings();
            auto it = keyBindings.begin();
            std::advance(it, itemIndex);
            if (keyBeingRebound == it->first)
            {
                keyBeingRebound = "";
            }
            else
            {
                keyBeingRebound = it->first;
                waitingForKeyRelease = true;
            }
            return;
        }
        else if (itemIndex == (int)keyManager.getKeyBindingsCount())
        {
            // Back button
            sceneWasRendered = false;  // Reset so we reinitialize when we come back
            if (_switchScene) _switchScene(ScenesEnum::SETTINGS);
            return;
        }
    }

    /**
     * Handle key rebinding process
     * @param in Current input state
     */
    void Controls::handleKeyBinding(const game::core::InputState& in)
    {
        if (keyBeingRebound.empty()) return;

        // Wait for key release if needed
        if (waitingForKeyRelease)
        {
            bool anyKeyPressed = false;
            // Check if any key is still pressed
            for (int i = 0; i < 512; ++i) // Check all possible keys
            {
                if (R.isKeyDown(static_cast<renderer::Key>(i)))
                {
                    anyKeyPressed = true;
                    break;
                }
            }
            if (!anyKeyPressed)
            {
                waitingForKeyRelease = false;
            }
            return;
        }

        // Look for newly pressed key
        for (int i = 0; i < 512; ++i)
        {
            renderer::Key key = static_cast<renderer::Key>(i);
            if (R.isKeyDown(key))
            {
                // Skip escape key (used for canceling)
                if (key == renderer::Key::Escape)
                {
                    keyBeingRebound = "";
                    return;
                }

                std::string existingAction = keyManager.getActionForKey(key);
                if (!existingAction.empty() && existingAction != keyBeingRebound)
                {
                    return;
                }
                // Set new key binding
                keyManager.setKeyForAction(keyBeingRebound, key, &R);
                keyManager.saveKeyBindings(&R);
                keyBeingRebound = "";
                waitingForKeyRelease = true;
                ignoreNavigationThisFrame = true;
                return;
            }
        }
    }
} // namespace controls