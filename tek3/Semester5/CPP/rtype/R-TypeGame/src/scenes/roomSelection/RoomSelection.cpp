/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RoomSelection
*/

#include "RoomSelection.hpp"
#include "config/ConfigLoader.hpp"
#include "game/keybindings/KeyBindingsManager.hpp"
#include "engine/logger/Logger.hpp"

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
#include "config/RuntimeConfig.hpp"

namespace roomselection
{

    /**
     * RoomSelection constructor: initialize config loader
     * @param renderer Reference to the renderer
     * @param switchScene Function to switch scenes
     */
    RoomSelection::RoomSelection(renderer::IRenderer& renderer, SwitchSceneFunction switchScene)
        : SceneGUI(renderer, switchScene)
    {
        _getAvailableRooms();
    }

    /**
     * Update room selection scene: handle input for navigation and adjustments
     * @param dt Delta time since last frame
     * @param in Current input state
     */
    void RoomSelection::update(float dt, const game::core::InputState& in)
    {
        elapsedTimeSinceLastFetch += dt;
        if (elapsedTimeSinceLastFetch >= FETCH_INTERVAL) {
            _getAvailableRooms();
            elapsedTimeSinceLastFetch = 0.0f;
        }
        if (isConnecting) {
            _connectToCurrentSelectedRoom();
            isConnecting = false;
            return;
        }

        bool upCurrentlyPressed     = R.isKeyDown(renderer::Key::Up)     || R.getControllerAxisValue(1) < -0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowUp);
        bool downCurrentlyPressed   = R.isKeyDown(renderer::Key::Down)   || R.getControllerAxisValue(1) >  0.4f || R.isControllerButtonDown(renderer::ControllerButton::ArrowDown);
        bool enterCurrentlyPressed  = R.isKeyDown(renderer::Key::Enter)  || R.isControllerButtonDown(renderer::ControllerButton::ButtonA);
        bool escapeCurrentlyPressed = R.isKeyDown(renderer::Key::Escape) || R.isControllerButtonDown(renderer::ControllerButton::ButtonB);

        if (escapeCurrentlyPressed && !_escapeWasPressed)
        {
            if (_switchScene)
                _switchScene(ScenesEnum::MENU);
        }
        if (upCurrentlyPressed && !_upWasPressed)
        {
            _selectedRoomIndex--;
        }
        if (downCurrentlyPressed && !_downWasPressed)
        {
            _selectedRoomIndex++;
        }
        if (enterCurrentlyPressed && !_enterWasPressed)
        {
            if (_availableRooms.empty())
                return;

            const auto& selectedRoom = _availableRooms[_selectedRoomIndex];
            isConnecting = true;
        }

        _escapeWasPressed = escapeCurrentlyPressed;
        _enterWasPressed = enterCurrentlyPressed;
        _upWasPressed = upCurrentlyPressed;
        _downWasPressed = downCurrentlyPressed;

        if (_availableRooms.empty()) {
            _selectedRoomIndex = 0;
            return;
        }
        _selectedRoomIndex = std::clamp(_selectedRoomIndex, 0, static_cast<int>(_availableRooms.size()) - 1);
    }

    /**
     * Render the room selection scene
     * Draw background and UI elements
     */
    void RoomSelection::render()
    {
        if (!sceneWasRendered) {
            sceneWasRendered = true;
        }
        // Background rendering, reload when mode changes
        static renderer::TextureHandle _backgroundTexture{-1};
        static int lastModeIndex = -1;
        int currentColorblindModeIndex = R.getColorblindMode();

        // Reload background if mode changed
        if (lastModeIndex != currentColorblindModeIndex)
        {
            if (_backgroundTexture.id >= 0) R.unloadTexture(_backgroundTexture);
            _backgroundTexture = R.loadColorblindTexture("assets/background/menus/bg_settings");
            lastModeIndex = currentColorblindModeIndex;
        }

        if (_backgroundTexture.id < 0)
        {
            LOG_ERROR_TO_FILE("Failed to load background texture for RoomSelection scene");
        }

        R.drawTexture(_backgroundTexture, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT);

        R.drawCenteredText("Select a Room to Join", SCREEN_WIDTH, 100.0f, 30, {255, 255, 255, 255});

        if (_availableRooms.empty()) {
            R.drawCenteredText("No available rooms found.", SCREEN_WIDTH, SCREEN_HEIGHT / 2, 20, {255, 255, 255, 255});
        }

        for (int i = _selectedRoomPage * 5; i < _availableRooms.size() && i < (_selectedRoomPage + 1) * 5; ++i) {
            const auto& room = _availableRooms[i];

            int         maxPlayers     = room.getMaxPlayer();
            int         currentPlayers = room.getCurrentPlayer();
            std::string roomName       = room.getName();
            std::string difficultyStr;
            switch (room.getDifficulty()) {
                case 1:
                    difficultyStr = "Easy";
                    break;
                case 2:
                    difficultyStr = "Normal";
                    break;
                case 3:
                    difficultyStr = "Hard";
                    break;
                default:
                    difficultyStr = "Unknown";
                    break;
            }
            std::string stageStr;
            switch (room.getMode()) {
                case 0:
                    stageStr = "Classic";
                    break;
                case 1:
                    stageStr = "Endless";
                    break;
                case 2:
                    stageStr = "Boss";
                    break;
                default:
                    stageStr = "Unknown";
                    break;
            }

            uint32_t setColor = (i == _selectedRoomIndex) ? 0x555555FF : 0x333333FF;
            uint32_t setHover = (i == _selectedRoomIndex) ? 0x888888FF : 0x666666FF;
            if (R.drawButton(BUTTON_X_OFFSET, BUTTON_Y_OFFSET + (i % 5) * (BUTTON_Y_SPACING + BUTTON_HEIGHT), BUTTON_WIDTH, BUTTON_HEIGHT,
                             roomName + " (" + std::to_string(currentPlayers) + "/" + std::to_string(maxPlayers) + ") - " + stageStr + " - " + difficultyStr,
                             setColor, setHover))
            {
                if (_availableRooms.empty())
                    return;

                _selectedRoom = _availableRooms[i];
                isConnecting = true;
            }

        }

        if (_availableRooms.size() > 5) {
            std::string prevText = (_selectedRoomPage > 0) ? "<" : "";
            std::string nextText = ((_selectedRoomPage + 1) * 5 < _availableRooms.size()) ? ">" : "";
            std::vector<std::string> pageButtonsLabels = { prevText, nextText };
            std::vector<std::function<void()>> pageButtonsOnClick = {
                [this]() {
                    if (_selectedRoomPage > 0) {
                        _selectedRoomPage--;
                        _selectedRoomIndex = _selectedRoomPage * 5;
                    }
                },
                [this]() {
                    if ((_selectedRoomPage + 1) * 5 < _availableRooms.size()) {
                        _selectedRoomPage++;
                        _selectedRoomIndex = _selectedRoomPage * 5;
                    }
                }
            };
            _drawMultiplesCenteredButtons(SCREEN_HEIGHT - 280.0f - ARROW_BUTTON_SIZE, ARROW_BUTTON_SIZE, ARROW_BUTTON_SIZE, 150.0f, pageButtonsLabels, pageButtonsOnClick);
            R.drawCenteredText(("Page " + std::to_string(_selectedRoomPage + 1)).c_str(), SCREEN_WIDTH, SCREEN_HEIGHT - (260.0f + ARROW_BUTTON_SIZE * 1.5), 20, {255, 255, 255, 255});
        }

        std::vector<std::string> buttonLabels = { "Back", "Refresh" };
        std::vector<std::function<void()>> onClick = {
            [this]() { _switchToMenu(); },
            [this]() { _getAvailableRooms(); }
        };
        _drawMultiplesCenteredButtons(SCREEN_HEIGHT - 260.0f, SECONDARY_BUTTON_WIDTH, SECONDARY_BUTTON_HEIGHT, 100.0f, buttonLabels, onClick);
    }

    /**
     * Retrieve available rooms from the server
     */
    void RoomSelection::_getAvailableRooms()
    {
        _availableRooms = _api.fetchServers();
    }

    /**
     * Draw multiple centered buttons with given labels and actions
     * @param yPos Y position to start drawing buttons
     * @param ButtonWidth Width of each button
     * @param ButtonHeight Height of each button
     * @param spacing Spacing between buttons
     * @param buttonLabels Labels for each button
     * @param onClick Functions to call on button click
     */
    void RoomSelection::_drawMultiplesCenteredButtons(float yPos, int ButtonWidth, int ButtonHeight, int spacing,
                                                     const std::vector<std::string>& buttonLabels,
                                                     std::vector<std::function<void()>>& onClick)
    {
        const float centerX = SCREEN_WIDTH / 2.0f;

        uint32_t btnColor = 0x333333FF;
        uint32_t btnHover = 0x555555FF;
        size_t buttonAmount = buttonLabels.size();

        float totalWidth = buttonAmount * ButtonWidth + (buttonAmount - 1) * spacing;
        float startX = centerX - (totalWidth / 2.0f);

        for (size_t i = 0; i < buttonLabels.size(); ++i)
        {
            float xPos = startX + i * (ButtonWidth + spacing);
            float yPosAdjusted = yPos;

            if (buttonLabels[i].empty())
                continue;
            if (R.drawButton(xPos, yPosAdjusted, ButtonWidth, ButtonHeight, buttonLabels[i], btnColor, btnHover))
            {
                if (onClick.size() > i)
                {
                    onClick[i]();
                }
            }
        }
    }

    void RoomSelection::_switchToMenu()
    {
        if (_switchScene)
            _switchScene(ScenesEnum::MENU);
    }

    /**
     * Connect to the currently selected room
     */
    void RoomSelection::_connectToCurrentSelectedRoom()
    {
        if (_selectedRoomIndex < 0 || _selectedRoomIndex >= static_cast<int>(_availableRooms.size())) {
            LOG_ERROR_TO_FILE("Invalid room selection index: " + std::to_string(_selectedRoomIndex));
            return;
        }
        if (_availableRooms.empty()) {
            LOG_ERROR_TO_FILE("No available rooms to connect to.");
            return;
        }
        if (_selectedRoom.getIp().empty() || _selectedRoom.getPort() == 0) {
            LOG_ERROR_TO_FILE("Selected room has invalid IP or port.");
            return;
        }

        int difficulty = _selectedRoom.getDifficulty();
        if (difficulty < 1 || difficulty > 3)
            difficulty = 2;
        game::config::RuntimeConfig::setDifficulty(difficulty);

        auto clientEventBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::CLIENT_EVENT_BUS);
        if (clientEventBus) {
            clientEventBus->publish(engine::event::RoomConnectionEvent(_selectedRoom.getIp(), _selectedRoom.getPrivateIp(), _selectedRoom.getPort()));
        }

    }
}
