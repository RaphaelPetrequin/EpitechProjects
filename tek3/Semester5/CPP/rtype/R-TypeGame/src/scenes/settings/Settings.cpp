/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Settings
*/

#include "Settings.hpp"
#include "config/ConfigLoader.hpp"
#include "game/keybindings/KeyBindingsManager.hpp"
#include "game/audio/Audio.hpp"
#include "events/AccessibilityConfigChangedEvent.hpp"
#include "engine/eventBus/EventBusManager.hpp"

#include <fstream>
#include <map>
#include <sstream>
#ifdef _WIN32
    #include <direct.h>
#else
    #include <sys/stat.h>
#endif

#include <iostream>

namespace settings
{

    /**
     * Settings constructor: initialize config loader
     * @param renderer Reference to the renderer
     * @param switchScene Function to switch scenes
     */
    Settings::Settings(renderer::IRenderer& renderer, SwitchSceneFunction switchScene)
        : SceneGUI(renderer, switchScene), config("config/game.cfg")
    {
        config.load();
    }

    /**
     * Start the settings scene: load config and subscribe to EventBus
     */
    void Settings::startScene()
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
    void Settings::loadAccessibilityConfig()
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
    void Settings::onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event)
    {
        // Reload the config when it changes
        loadAccessibilityConfig();
    }

    /**
     * Update settings scene: handle input for navigation and adjustments
     * @param dt Delta time since last frame
     * @param in Current input state
     */
    void Settings::update(float dt, const game::core::InputState& in)
    {
        bool enterCurrentlyPressed = R.isKeyDown(renderer::Key::Enter)   || R.isControllerButtonDown(renderer::ControllerButton::ButtonA);
        bool escapeCurrentlyPressed = R.isKeyDown(renderer::Key::Escape) || R.isControllerButtonDown(renderer::ControllerButton::ButtonB);
        bool upCurrentlyPressed    = R.isKeyDown(renderer::Key::Up)      || R.getControllerAxisValue(1) < -0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowUp);
        bool downCurrentlyPressed  = R.isKeyDown(renderer::Key::Down)    || R.getControllerAxisValue(1) >  0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowDown);
        bool leftCurrentlyPressed  = R.isKeyDown(renderer::Key::Left)    || R.getControllerAxisValue(0) < -0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowLeft);
        bool rightCurrentlyPressed = R.isKeyDown(renderer::Key::Right)   || R.getControllerAxisValue(0) >  0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowRight);

        if (needsReinitialization) {
            selectedMenuIndex = 0;
            justReturnedToScene = true;
            needsReinitialization = false;
        }

        // vertical navigation
        if (upCurrentlyPressed && !upWasPressed) {
            selectedMenuIndex = (selectedMenuIndex - 1 + getMenuItemCount()) % getMenuItemCount();
            justReturnedToScene = false;  // Clear flag on navigation
        }
        if (downCurrentlyPressed && !downWasPressed) {
            selectedMenuIndex = (selectedMenuIndex + 1) % getMenuItemCount();
            justReturnedToScene = false;  // Clear flag on navigation
        }

        // horizontal input
        if ((leftCurrentlyPressed && !leftWasPressed) || (rightCurrentlyPressed && !rightWasPressed))
        {
            if (selectedMenuIndex < 3) {
                handleSliderAdjustment(selectedMenuIndex, rightCurrentlyPressed);
            } else {
                if (rightCurrentlyPressed && !rightWasPressed) {
                    if (selectedMenuIndex >= 3 && selectedMenuIndex <= 5) {
                        selectedMenuIndex = 6;
                    }
                }
                if (leftCurrentlyPressed && !leftWasPressed) {
                    if (selectedMenuIndex >= 6 && selectedMenuIndex <= 8) {
                        selectedMenuIndex = 5;
                    }
                }
            }
        }

        if (enterCurrentlyPressed && !enterWasPressed && !justReturnedToScene) {
            handleMenuItemActivation(selectedMenuIndex);
        }

        // Clear the justReturnedToScene flag after first update
        if (justReturnedToScene && !enterCurrentlyPressed) {
            justReturnedToScene = false;
        }

        // Handle escape key to go back to menu
        if (escapeCurrentlyPressed && !escapeWasPressed)
        {
            if (_switchScene) _switchScene(ScenesEnum::MENU);
        }
        escapeWasPressed = escapeCurrentlyPressed;
        upWasPressed    = upCurrentlyPressed;
        downWasPressed  = downCurrentlyPressed;
        leftWasPressed  = leftCurrentlyPressed;
        rightWasPressed = rightCurrentlyPressed;
        enterWasPressed = enterCurrentlyPressed;
    }

    /**
     * Write UI config file with language and font size
     * @param isFrench True if language is French, false for English
     * @param fontSize Current font size
     */
    static void writeUIConfig(bool isFrench, float fontSize)
    {
        #ifdef _WIN32
                _mkdir("config");
        #else
                mkdir("config", 0777);
        #endif
                std::ofstream f("config/ui.cfg");
                if (f.is_open())
                {
                    f << "language=" << (isFrench ? "FR" : "EN") << "\n";
                    f << "fontSize=" << (int) fontSize << "\n";
                    f.close();
                }
    }

    /**
     * Render the settings scene: draw background, sliders, buttons, and highlights
     * Uses ConfigLoader to get and set configuration values
     */
    void Settings::render()
    {
        static bool initialized = false;

        if (!initialized) {
            config.load();
            initialized = true;
        }

        // On first render after returning to this scene, mark for reinitialization
        if (!sceneWasRendered) {
            needsReinitialization = true;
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

        R.drawRect(PANEL_X, PANEL_Y, 0, PANEL_W, PANEL_H, 1.0f, 0x22222200);
        R.drawRect(PANEL_X, PANEL_Y, 0, PANEL_W, PANEL_H, 1.0f, 0xFFFFFF00);

        // Music Volume Slider
        if (R.isMouseOver(SLIDER_X, PANEL_Y + OFFSET_MUSIC_Y, SLIDER_W, SLIDER_H))
        {
            selectedMenuIndex = 0;
        }
        float currentMusicVolume = config.getFloat("musicVolume", 50.0f);
        float newMusicVolume = R.drawSlider(SLIDER_X, PANEL_Y + OFFSET_MUSIC_Y, SLIDER_W, SLIDER_H, currentMusicVolume, 0.0f, 100.0f, config.getBool("isFrench", false) ? "Volume Musique" : "Music Volume", 0x666666FF, 0xAAAAAAFF, 0xFFFFFFFF, (int)config.getFloat("fontSize", 15.0f));
        if (selectedMenuIndex == 0)
        {
            R.drawRect(SLIDER_HIGHLIGHT_X, PANEL_Y + OFFSET_MUSIC_Y + 15, 0, SLIDER_HIGHLIGHT_W, SLIDER_HIGHLIGHT_H, 1.0f, 0xFFFFFF22);
        }
        if (newMusicVolume != currentMusicVolume) {
            config.setFloat("musicVolume", newMusicVolume);
            config.save();
        }

        // SFX Volume Slider
        if (R.isMouseOver(SLIDER_X, PANEL_Y + OFFSET_SFX_Y, SLIDER_W, SLIDER_H))
        {
            selectedMenuIndex = 1;
        }

        float currentSfxVolume = config.getFloat("sfxVolume", 75.0f);
        float newSfxVolume = R.drawSlider(SLIDER_X, PANEL_Y + OFFSET_SFX_Y, SLIDER_W, SLIDER_H, currentSfxVolume, 0.0f, 100.0f, config.getBool("isFrench", false) ? "Volume des Effets Sonores" : "Sound Effect Volume", 0x666666FF, 0xAAAAAAFF, 0xFFFFFFFF, (int)config.getFloat("fontSize", 15.0f));
        if (selectedMenuIndex == 1)
        {
            R.drawRect(SLIDER_HIGHLIGHT_X, PANEL_Y + OFFSET_SFX_Y + 15, 0, SLIDER_HIGHLIGHT_W, SLIDER_HIGHLIGHT_H, 1.0f, 0xFFFFFF22);
        }
        if (newSfxVolume != currentSfxVolume) {
            config.setFloat("sfxVolume", newSfxVolume);
            config.save();
        }

        // Font Size Slider
        if (R.isMouseOver(SLIDER_X, PANEL_Y + OFFSET_FONT_Y, SLIDER_W, SLIDER_H))
        {
            selectedMenuIndex = 2;
        }

        float currentFontSize = config.getFloat("fontSize", 15.0f);
        float newFontSize = R.drawSlider(SLIDER_X, PANEL_Y + OFFSET_FONT_Y, SLIDER_W, SLIDER_H, currentFontSize, 8.0f, 28.0f, config.getBool("isFrench", false) ? "Taille de Police" : "Font Size", 0x666666FF, 0xAAAAAAFF, 0xFFFFFFFF, (int)currentFontSize);
        if (selectedMenuIndex == 2)
        {
            R.drawRect(SLIDER_HIGHLIGHT_X, PANEL_Y + OFFSET_FONT_Y + 15, 0, SLIDER_HIGHLIGHT_W, SLIDER_HIGHLIGHT_H, 1.0f, 0xFFFFFF22);
        }
        if (newFontSize != currentFontSize) {
            config.setFloat("fontSize", newFontSize);
            config.save();
            writeUIConfig(config.getBool("isFrench", false), newFontSize);
        }

        // Controls Button - Navigate to separate Controls scene
        if (R.isMouseOver(BUTTON_X, PANEL_Y + OFFSET_CONTROLS_Y, BUTTON_W, BUTTON_H))
        {
            selectedMenuIndex = 3;
        }

        uint32_t controlsButtonColor = (selectedMenuIndex == 3) ? 0x555555FF : 0x333333FF;
        uint32_t controlsHoverColor = (selectedMenuIndex == 3) ? 0x888888FF : 0x666666FF;
        if (R.drawButton(BUTTON_X, PANEL_Y + OFFSET_CONTROLS_Y, BUTTON_W, BUTTON_H, config.getBool("isFrench", false) ? "Commandes" : "Controls", controlsButtonColor, controlsHoverColor, 0xFFFFFFFF, (int)currentFontSize))
        {
            sceneWasRendered = false;
            if (_switchScene) _switchScene(ScenesEnum::CONTROLS);
        }
        if (selectedMenuIndex == 3)
        {
            R.drawRect(BUTTON_HIGHLIGHT_X, PANEL_Y + OFFSET_CONTROLS_Y + 30, 0, BUTTON_HIGHLIGHT_W, BUTTON_HIGHLIGHT_H, 1.0f, 0xFFFFFF22);
        }

        // Language Button
        if (R.isMouseOver(BUTTON_X, PANEL_Y + OFFSET_LANG_Y, BUTTON_W, BUTTON_H))
        {
            selectedMenuIndex = 4;
        }

        uint32_t languageButtonColor = (selectedMenuIndex == 4) ? 0x555555FF : 0x333333FF;
        uint32_t languageHoverColor = (selectedMenuIndex == 4) ? 0x888888FF : 0x666666FF;
        bool currentIsFrench = config.getBool("isFrench", false);
        if (R.drawButton(BUTTON_X, PANEL_Y + OFFSET_LANG_Y, BUTTON_W, BUTTON_H, currentIsFrench ? "Langue" : "Language", languageButtonColor, languageHoverColor, 0xFFFFFFFF, (int)currentFontSize))
        {
            config.setBool("isFrench", !currentIsFrench);
            config.save();
            writeUIConfig(!currentIsFrench, currentFontSize);
        }
        if (selectedMenuIndex == 4)
        {
            R.drawRect(BUTTON_HIGHLIGHT_X, PANEL_Y + OFFSET_LANG_Y + 30, 0, BUTTON_HIGHLIGHT_W, BUTTON_HIGHLIGHT_H, 1.0f, 0xFFFFFF22);
        }

        // Accessibility button
        if(R.isMouseOver(BUTTON_X, PANEL_Y + OFFSET_ACCESSIBILITY_Y, BUTTON_W, BUTTON_H))
        {
            selectedMenuIndex = 5;
        }

        uint32_t accessibilityButtonColor = (selectedMenuIndex == 5) ? 0x555555FF : 0x333333FF;
        uint32_t accessibilityHoverColor = (selectedMenuIndex == 5) ? 0x888888FF : 0x666666FF;
        if (R.drawButton(BUTTON_X, PANEL_Y + OFFSET_ACCESSIBILITY_Y, BUTTON_W, BUTTON_H, config.getBool("isFrench", false) ? "Accessibilité" : "Accessibility", accessibilityButtonColor, accessibilityHoverColor, 0xFFFFFFFF, (int)currentFontSize))
        {
            sceneWasRendered = false;
            if (_switchScene) _switchScene(ScenesEnum::ACCESSIBILITY);
        }
        if (selectedMenuIndex == 5)
        {
            R.drawRect(BUTTON_HIGHLIGHT_X, PANEL_Y + OFFSET_ACCESSIBILITY_Y + 30, 0, BUTTON_HIGHLIGHT_W, BUTTON_HIGHLIGHT_H, 1.0f, 0xFFFFFF22);
        }

        // Reset Button
        int resetButtonIndex = 6;

        if (R.isMouseOver(BACK_BTN_X, PANEL_Y + OFFSET_RESET_Y, BACK_BTN_W, BACK_BTN_H))
        {
            selectedMenuIndex = resetButtonIndex;
        }

        uint32_t resetButtonColor = (selectedMenuIndex == resetButtonIndex) ? 0x555555FF : 0x333333FF;
        uint32_t resetHoverColor = (selectedMenuIndex == resetButtonIndex) ? 0x888888FF : 0x666666FF;
        if (R.drawButton(BACK_BTN_X, PANEL_Y + OFFSET_RESET_Y, BACK_BTN_W, BACK_BTN_H, config.getBool("isFrench", false) ? "Réinitialiser" : "Reset", resetButtonColor, resetHoverColor, 0xFFFFFFFF, (int)currentFontSize))
            resetToDefaults();
        if (selectedMenuIndex == resetButtonIndex)
        {
            R.drawRect(BACK_BTN_HIGHLIGHT_X, PANEL_Y + OFFSET_RESET_Y + 25, 0, BACK_BTN_W, BACK_BTN_H, 1.0f, 0xFFFFFF22);
        }

        // Back Button
        int      backButtonIndex = 7;

        if (R.isMouseOver(BACK_BTN_X, PANEL_Y + OFFSET_BACK_Y, BACK_BTN_W, BACK_BTN_H))
        {
            selectedMenuIndex = backButtonIndex;
        }

        uint32_t backButtonColor = (selectedMenuIndex == backButtonIndex) ? 0x888888FF : 0x444444FF;
        uint32_t backHoverColor = (selectedMenuIndex == backButtonIndex) ? 0xAAAAAAFF : 0x666666FF;
        if (R.drawButton(BACK_BTN_X, PANEL_Y + OFFSET_BACK_Y, BACK_BTN_W, BACK_BTN_H, config.getBool("isFrench", false) ? "Retour" : "Back", backButtonColor, backHoverColor, 0xFFFFFFFF, (int)config.getFloat("fontSize", 15.0f)))
            if (_switchScene) _switchScene(ScenesEnum::MENU);
        if (selectedMenuIndex == backButtonIndex)
        {
            R.drawRect(BACK_BTN_HIGHLIGHT_X, PANEL_Y + OFFSET_BACK_Y + 25, 0, BACK_BTN_W, BACK_BTN_H, 1.0f, 0xFFFFFF22);
        }

        // Exit Button
        int exitButtonIndex = 8;

        if (R.isMouseOver(BACK_BTN_X, PANEL_Y + OFFSET_EXIT_Y, BACK_BTN_W, BACK_BTN_H))
        {
            selectedMenuIndex = exitButtonIndex;
        }

        uint32_t exitButtonColor = (selectedMenuIndex == exitButtonIndex) ? 0xAA3333FF : 0x663333FF;
        uint32_t exitHoverColor = (selectedMenuIndex == exitButtonIndex) ? 0xDD4444FF : 0x884444FF;
        if (R.drawButton(BACK_BTN_X, PANEL_Y + OFFSET_EXIT_Y, BACK_BTN_W, BACK_BTN_H, config.getBool("isFrench", false) ? "Quitter" : "Exit", exitButtonColor, exitHoverColor, 0xFFFFFFFF, (int)config.getFloat("fontSize", 15.0f)))
            R.requestClose();
        if (selectedMenuIndex == exitButtonIndex)
        {
            R.drawRect(BACK_BTN_HIGHLIGHT_X, PANEL_Y + OFFSET_EXIT_Y + 25, 0, BACK_BTN_W, BACK_BTN_H, 1.0f, 0xFFFFFF22);
        }

        static int lastSpokenIndex = -1;
        if (screenReaderEnabled && selectedMenuIndex != lastSpokenIndex)
        {
            std::string soundKey;

            switch (selectedMenuIndex) {
                case 0:
                    soundKey = isFrenchact ? "volmusique" : "musicvol";
                    break;
                case 1:
                    soundKey = isFrenchact ? "voleffetssonores" : "soundeffectvol";
                    break;
                case 2:
                    soundKey = isFrenchact ? "taillepolice" : "fontsize";
                    break;
                case 3:
                    soundKey = isFrenchact ? "commande" : "controls";
                    break;
                case 4:
                    soundKey = isFrenchact ? "langue" : "language";
                    break;
                case 5:
                    soundKey = isFrenchact ? "accessibilite" : "accessibility";
                    break;
                case 6:
                    soundKey = isFrenchact ? "reinitialiser" : "reset";
                    break;
                case 7:
                    soundKey = isFrenchact ? "retour" : "back";
                    break;
                case 8:
                    soundKey = isFrenchact ? "quitter" : "exit";
                    break;
                default:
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
     * Reset settings to default values
     */
    void Settings::resetToDefaults()
    {
        config.setFloat("musicVolume", 50.0f);
        config.setFloat("sfxVolume", 75.0f);
        config.setFloat("fontSize", 15.0f);
        config.setBool("isFrench", false);
        config.save();
        writeUIConfig(false, 15.0f);
        game::keybindings::KeyBindingsManager::getInstance().resetToDefaults();
        game::keybindings::KeyBindingsManager::getInstance().saveKeyBindings(&R);
        R.setColorblindMode(0);
        game::config::ConfigLoader accessibilityConfig("config/accessibility.cfg");
        accessibilityConfig.setInt("colorblindMode", 0);
        accessibilityConfig.setBool("removeBackground", false);
        accessibilityConfig.setBool("screenReader", false);
        accessibilityConfig.setBool("slowMotion", false);
        accessibilityConfig.save();
    }

    /**
     * Get the total number of menu items for navigation
     * @return Number of menu items
     */
    int Settings::getMenuItemCount()
    {
        return 9; // 3 sliders (Music, SFX, Font) + Controls + Language + Accessibility + Reset + Back + Exit
    }

    /**
     * Handle activation of menu items based on index
     * @param itemIndex Index of the activated menu item
     */
    void Settings::handleMenuItemActivation(int itemIndex)
    {
        // Handle main menu navigation
        if (itemIndex < 3) return; // sliders
        if (itemIndex == 3) {
            sceneWasRendered = false;
            if (_switchScene) _switchScene(ScenesEnum::CONTROLS);
            return;
        } // Controls button
        if (itemIndex == 4) {
            bool currentFrench = config.getBool("isFrench", false);
            config.setBool("isFrench", !currentFrench);
            config.save();
            writeUIConfig(!currentFrench, config.getFloat("fontSize", 15.0f));
            return;
        } // Language button
        if (itemIndex == 5) {
            sceneWasRendered = false;
            if (_switchScene) _switchScene(ScenesEnum::ACCESSIBILITY);
            return;
        } // Accessibility button
        if (itemIndex == 6) { resetToDefaults(); return; } // Reset button
        if (itemIndex == 7) { if (_switchScene) _switchScene(ScenesEnum::MENU); return; } // Back button
        if (itemIndex == 8) { R.requestClose(); return; } // Exit button
    }

    /**
     * Adjust slider values based on index and direction
     * @param itemIndex Index of the slider to adjust
     * @param increase True to increase value, false to decrease
     */
    void Settings::handleSliderAdjustment(int itemIndex, bool increase)
    {
        float step = increase ? 1.0f : -1.0f;
        if (itemIndex == 0) {
            float currentMusic = config.getFloat("musicVolume", 50.0f);
            float newMusic = std::max(0.0f, std::min(100.0f, currentMusic + step * 5.0f));
            config.setFloat("musicVolume", newMusic);
            config.save();
        }
        else if (itemIndex == 1) {
            float currentSfx = config.getFloat("sfxVolume", 50.0f);
            float newSfx = std::max(0.0f, std::min(100.0f, currentSfx + step * 5.0f));
            config.setFloat("sfxVolume", newSfx);
            config.save();
        }
        else if (itemIndex == 2) {
            float currentFont = config.getFloat("fontSize", 15.0f);
            float newFont = std::max(8.0f, std::min(28.0f, currentFont + step));
            config.setFloat("fontSize", newFont);
            config.save();
        }
    }
} // namespace settings
