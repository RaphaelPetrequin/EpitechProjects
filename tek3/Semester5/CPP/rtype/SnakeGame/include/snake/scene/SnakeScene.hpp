/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SnakeScene
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "game/core/InputState.hpp"
#include "game/core/RenderPass.hpp"
#include "game/scene/SceneECS.hpp"
#include "snake/component/Components.hpp"
#include "snake/system/SnakeCollisionSystem.hpp"
#include "snake/system/SnakeInputSystem.hpp"
#include "snake/system/SnakeMovementSystem.hpp"

#include <deque>
#include <optional>
#include <random>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace snake::scene
{
    class SnakeScene : public game::scene::SceneECS
    {
      public:
        SnakeScene(engine::Coordinator& ref,
                   renderer::IRenderer& renderer,
                   unsigned             clientId,
                   SwitchSceneFunction  switchScene = nullptr);
        ~SnakeScene() override = default;

        void update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in) override;
        void render() override;

        void addEnemy(int, int, int, int, float, float, float, int) override
        {
            (void) 0;
        }

        void addTriPointEnemy(int, int, int, int, int, int, int, int) override
        {
            (void) 0;
        }

        void startScene() override;

        void loadAssets() override;

        void removePlayer(int _) override
        {
            (void) _;
        }

        void update(float dt, game::core::InputState const& in) override
        {
            (void) dt;
            (void) in;
        }

        std::tuple<int, int> getPlayerPosition(int) const override
        {
            return std::make_tuple(0, 0);
        }

        void setPlayerPosition(int, int, int) override
        { }

        void addPlayer(int, int, int) override
        { }

      private:
        enum class Direction
        {
            Up,
            Down,
            Left,
            Right
        };

      public:
        static constexpr float    MOVE_INTERVAL_BASE = 0.16f;
        static constexpr float    MOVE_INTERVAL_MIN  = 0.055f;
        static constexpr unsigned HEAD_COLOR         = 0x4CAF50FF;
        static constexpr unsigned BODY_COLOR         = 0x2E7D32FF;
        static constexpr unsigned FOOD_COLOR         = 0xFF7043FF;
        static constexpr unsigned GRID_COLOR         = 0x1C1C1CFF;
        static constexpr unsigned BACKGROUND_TINT    = 0x111111FF;

      private:
        std::shared_ptr<SnakeInputSystem>     inputSystem{nullptr};
        std::shared_ptr<SnakeMovementSystem>  movementSystem{nullptr};
        std::shared_ptr<SnakeCollisionSystem> collisionSystem{nullptr};

        engine::Entity                 foodEntity{0};
        bool                           hasFood{false};
        snake::component::GridPosition foodGrid{};
        std::unordered_set<int>        activePlayers;

        Direction currentDirection{Direction::Right};
        Direction pendingDirection{Direction::Right};

        float moveTimer{0.f};
        int   pendingGrowth{0};
        int   score{0};

        bool         initialized{false};
        std::mt19937 randomEngine;
        bool         restartLatch{false};
        bool         gameOver{false};
        int          finalScore{0};
        // small grace period after restarting during which collisions are ignored
        float restartTimer{0.f};

        void                           updateImpl(float dt, const game::core::InputState& input);
        void                           handleInput(const game::core::InputState& input);
        bool                           advanceSnake();
        void                           ensureSegmentEntities();
        void                           updateSegmentComponents();
        void                           spawnFood();
        snake::component::GridPosition pickRandomFreeCell();
        float                          currentMoveInterval() const;
        void                           resetGame();
        void                           drawGrid();
    };
} // namespace snake::scene
