/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Menu
*/

#include "Menu.hpp"
#include "game/audio/Audio.hpp"
#include "events/AccessibilityConfigChangedEvent.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "config/ConfigLoader.hpp"

#include <fstream>
#include <string>

namespace menu
{
    /**
     * Menu constructor: initialize with renderer and scene switch function
     * @param renderer Reference to the renderer
     * @param switchScene Function to switch scenes
     * @param gameStarted Function to check if the game has started
    */
    Menu::Menu(renderer::IRenderer& renderer, SwitchSceneFunction switchScene, GameStartedFunction gameStarted)
        : SceneGUI(renderer, switchScene), _gameStarted(gameStarted)
    {
        selectedItem = 0;
    }

    /**
     * Start the menu scene: load config and subscribe to EventBus
     */
    void Menu::startScene()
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
    void Menu::loadAccessibilityConfig()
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
    void Menu::onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event)
    {
        // Reload the config when it changes
        loadAccessibilityConfig();
    }

    /**
     * Update menu scene: handle input for navigation and selection
     * @param dt Delta time since last frame
     * @param in Current input state
     */
    void Menu::update(float dt, const game::core::InputState& in)
    {
        bool upCurrentlyPressed    = R.isKeyDown(renderer::Key::Up)    || R.getControllerAxisValue(1) < -0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowUp);
        bool downCurrentlyPressed  = R.isKeyDown(renderer::Key::Down)  || R.getControllerAxisValue(1) >  0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowDown);
        bool enterCurrentlyPressed = R.isKeyDown(renderer::Key::Enter) || R.isControllerButtonDown(renderer::ControllerButton::ButtonA);

        if (upCurrentlyPressed && !upWasPressed)
        {
            selectedItem = (selectedItem - 1 + 3) % 3;
        }
        if (downCurrentlyPressed && !downWasPressed)
        {
            selectedItem = (selectedItem + 1) % 3;
        }

        if (enterCurrentlyPressed && !enterWasPressed)
        {
            if (selectedItem == 0)
            {
                if (_switchScene) {
                    if (_gameStarted())
                        _switchScene(ScenesEnum::ClassicMode);
                    else
                        _switchScene(ScenesEnum::ROOM_SELECTION);
                }
            }
            else if (selectedItem == 1)
            {
                if (_switchScene)
                    _switchScene(ScenesEnum::SETTINGS);
            }
            else if (selectedItem == 2)
            {
                R.requestClose();
            }
        }

        upWasPressed    = upCurrentlyPressed;
        downWasPressed  = downCurrentlyPressed;
        enterWasPressed = enterCurrentlyPressed;
    }

    /**
     * Render the menu scene
     * Draw background and buttons with highlighting
     * @param R Reference to the renderer
     */
    void Menu::render()
    {
        bool screenReaderEnabled = cachedScreenReaderEnabled;
        bool isFrenchact = cachedIsFrench;

        // Load UI prefs (language + font) from config if present
        bool isFrench = false;
        int  fontSize = 18;
        {
            std::ifstream f("config/ui.cfg");
            if (f.is_open())
            {
                std::string line;
                while (std::getline(f, line))
                {
                    if (line.rfind("language=", 0) == 0)
                    {
                        std::string v = line.substr(9);
                        if (v == "FR")
                            isFrench = true;
                        else
                            isFrench = false;
                    }
                    else if (line.rfind("fontSize=", 0) == 0)
                        try
                        {
                            fontSize = std::stoi(line.substr(9));
                        }
                        catch (...)
                        { }
                }
            }
        }

        // reload when colorblind mode changes
        static renderer::TextureHandle bg{-1};
        static int lastColorblindMode = -1;
        int currentMode = R.getColorblindMode();

        if (lastColorblindMode != currentMode)
        {
            if (bg.id >= 0) R.unloadTexture(bg);
            bg = R.loadColorblindTexture("assets/background/menus/bg_select");
            lastColorblindMode = currentMode;
        }

        if (bg.id >= 0)
            R.drawTexture(bg, 0, 0, 1920, 1080);
        else
            R.drawRect(0, 0, 0, 1920, 1080, 1.0f, 0x000000CC);
        float panelX = 600, panelY = 260, panelW = 720, panelH = 560;

        // Center buttons horizontally in panel (720px wide, buttons are 400px wide)
        float       btnX       = panelX + (panelW - 400) / 2; // panelX + 160
        float       btnY       = panelY + 200;
        const float btnSpacing = 100; // Even spacing between buttons

        // btnX, btnY déjà définis
        if (R.isMouseOver(btnX, btnY, 400, 60)) selectedItem = 0;
        if (R.isMouseOver(btnX, btnY + btnSpacing, 400, 60)) selectedItem = 1;
        if (R.isMouseOver(btnX, btnY + 2*btnSpacing, 400, 60)) selectedItem = 2;

        // Draw all buttons first
        uint32_t backColor = (selectedItem == 0) ? 0x888888FF : 0x444444FF;
        uint32_t backHover = (selectedItem == 0) ? 0xAAAAAAFF : 0x666666FF;

        // Is game started?
        std::string playButtonText;
        bool        gameStarted = _gameStarted ? _gameStarted() : false;
        if (gameStarted)
        {
            playButtonText = isFrench ? "Retourner au jeu" : "Back to game";
        }
        else
        {
            playButtonText = isFrench ? "Jouer" : "Play";
        }

        if (R.drawButton(btnX, btnY, 400, 60, playButtonText, backColor, backHover, 0xFFFFFFFF, fontSize)) {
            if (_switchScene) {
                if (gameStarted) {
                    _switchScene(ScenesEnum::ClassicMode);
                } else {
                    _switchScene(ScenesEnum::ROOM_SELECTION);
                }
            }
        }

        uint32_t setColor = (selectedItem == 1) ? 0x555555FF : 0x333333FF;
        uint32_t setHover = (selectedItem == 1) ? 0x888888FF : 0x666666FF;
        if (R.drawButton(btnX, btnY + btnSpacing, 400, 60, isFrench ? "Paramètres" : "Settings", setColor, setHover, 0xFFFFFFFF, fontSize))
            if (_switchScene)
                _switchScene(ScenesEnum::SETTINGS);

        uint32_t exitColor = (selectedItem == 2) ? 0xAA3333FF : 0x663333FF;
        uint32_t exitHover = (selectedItem == 2) ? 0xDD4444FF : 0x884444FF;
        if (R.drawButton(btnX, btnY + 2 * btnSpacing, 400, 60, isFrench ? "Quitter le jeu" : "Exit game", exitColor, exitHover, 0xFFFFFFFF, fontSize))
            R.requestClose();

        // Highlight the selected button
        if (selectedItem == 0)
        {
            R.drawRect(btnX + 200, btnY + 30, 0, 390, 55, 1.0f, 0xFFFFFF22);
            // R.drawRect(btnX + 200, btnY + 30, 0, 385, 50, 1.0f, 0xFFFFFF33);
        }
        else if (selectedItem == 1)
        {
            R.drawRect(btnX + 200, btnY + btnSpacing + 30, 0, 390, 55, 1.0f, 0xFFFFFF22);
            // R.drawRect(btnX + 200, btnY + btnSpacing + 30, 0, 385, 50, 1.0f, 0xFFFFFF33);
        }
        else if (selectedItem == 2)
        {
            R.drawRect(btnX + 200, btnY + 2 * btnSpacing + 30, 0, 390, 55, 1.0f, 0xFFFFFF22);
            // R.drawRect(btnX + 200, btnY + 2 * btnSpacing + 30, 0, 385, 50, 1.0f, 0xFFFFFF33);
        }

        static int lastSpokenIndex = -1;
        if (screenReaderEnabled && selectedItem != lastSpokenIndex)
        {
            std::string soundKey;
            bool gameStarted = _gameStarted ? _gameStarted() : false;

            switch (selectedItem) {
                case 0:
                    if (gameStarted) {
                        soundKey = isFrenchact ? "retourjeu" : "backtogame";
                    } else {
                        soundKey = isFrenchact ? "jouer" : "play";
                    }
                    break;
                case 1:
                    soundKey = isFrenchact ? "parametres" : "settings";
                    break;
                case 2:
                    soundKey = isFrenchact ? "quitter" : "exit";
                    break;
            }
            game::audio::playScreenReaderSound(soundKey);
            lastSpokenIndex = selectedItem;
        }
    }

} // namespace menu
