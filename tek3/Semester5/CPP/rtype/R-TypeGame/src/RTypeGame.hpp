/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Game.hpp
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "engine/eventBus/EventBus.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "game/core/AGame.hpp"
#include "game/scene/IScene.hpp"
#include "scenes/loading/Loading.hpp"
#include "scenes/menu/Menu.hpp"
#include "scenes/settings/Settings.hpp"
#include "scenes/roomSelection/RoomSelection.hpp"
#include "scenes/controls/Controls.hpp"
#include "scenes/accessibility/Accessibility.hpp"
#include "scenes/classicMode/ClassicMode.hpp"
#include "scenes/endlessMode/EndlessMode.hpp"
#include "scenes/bossMode/BossMode.hpp"

#include <memory>

struct RTypeGame : public game::core::AGame
{
    RTypeGame(engine::Coordinator& ref, renderer::IRenderer& renderer,
              std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>> knownBuses);

    ~RTypeGame() = default;

    void update(float dt, const game::core::InputState& in) final;
    void update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in) final;

    void render() final;
    void switchScene(int sceneID) final;

    void SwitchToFirstECSScene(int sceneId) final;

    void setId(int id) final
    {
        AGame::setId(id);
        for (auto& scene : scenes)
        {
            if (scene->isEcsScene())
            {
                std::static_pointer_cast<game::scene::SceneECS>(scene)->setClientId(id);
            }
        }
    }

  private:
    void registerGameComponents();
    void registerGameSystems();
    void setGameSignatures();
};
