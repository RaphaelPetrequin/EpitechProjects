/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Game.cpp
*/

#pragma once
#include "../ScenesEnum.hpp"
#include "game/scene/SceneGUI.hpp"
#include "engine/event/RoomConnectionEvent.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "azure/AzureServerClass.hpp"
#include "azure/AzureAPI.hpp"
#include "config/ConfigLoader.hpp"

namespace roomselection
{
    const int SCREEN_WIDTH = 1920;
    const int SCREEN_HEIGHT = 1080;
  
    const int BUTTON_WIDTH = 450;
    const int BUTTON_HEIGHT = 80;
    const int BUTTON_X_OFFSET = (SCREEN_WIDTH - BUTTON_WIDTH) / 2;
    const int BUTTON_Y_OFFSET = 220;
    const int BUTTON_Y_SPACING = 30;

    const int SECONDARY_BUTTON_WIDTH = 150;
    const int SECONDARY_BUTTON_HEIGHT = 50;

    const int ARROW_BUTTON_SIZE = 30;

    class RoomSelection : public game::scene::SceneGUI
    {
      public:
        RoomSelection(renderer::IRenderer& renderer, SwitchSceneFunction switchScene = nullptr);
        ~RoomSelection() = default;

        void update(float dt, const game::core::InputState& in) override;
        void render() override;

      private:
        std::vector<network::azure::AzureServerClass> _availableRooms;
        network::azure::AzureAPI _api;

        renderer::TextureHandle _backgroundTexture;
        float elapsedTimeSinceLastFetch{0.0f};

        const float FETCH_INTERVAL{5.0f};

        bool _escapeWasPressed{true};
        bool _enterWasPressed{true};
        bool _upWasPressed{true};
        bool _downWasPressed{true};
        int  _selectedRoomIndex{0};
        int  _selectedRoomPage{0};

        int currentColorblindModeIndex;
        bool sceneWasRendered = false;

        network::azure::AzureServerClass _selectedRoom{"", "", "", 0, 0, 0};

        bool isConnecting{false};

        void _getAvailableRooms();

        void _drawMultiplesCenteredButtons(float yPos, int ButtonWidth, int ButtonHeight, int spacing,
                                           const std::vector<std::string>& buttonLabels,
                                           std::vector<std::function<void()>>& onClick);

        void _connectToCurrentSelectedRoom();

        void _switchToMenu();
    };

} // namespace roomselection
