/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SnakeGame
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "game/core/AGame.hpp"

#include <memory>
#include <unordered_map>
#include <vector>

namespace snake
{
    class SnakeGame : public game::core::AGame
    {
      public:
        SnakeGame(engine::Coordinator&                                                         ref,
                  renderer::IRenderer&                                                         renderer,
                  std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>> knownBuses);
        ~SnakeGame() override = default;

        void update(float dt, const game::core::InputState& in) override;
        void update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in) override;

        void render() override;
        void switchScene(int sceneID) override;

        void SwitchToFirstECSScene(int _) override
        {
            switchScene(0);
        }

        void setId(int id) override;

      private:
        void registerGameComponents();
        void registerGameSystems();
        void setGameSignatures();
    };
} // namespace snake
