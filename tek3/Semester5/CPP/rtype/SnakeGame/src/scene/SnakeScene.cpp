/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SnakeScene
*/

#include "snake/scene/SnakeScene.hpp"

#include "game/component/IComponents.hpp"
#include "renderer/Color.hpp"
#include "snake/component/Components.hpp"
#include "snake/constant/SnakeCells.hpp"
#include "snake/constant/SnakeColors.hpp"
#include "snake/system/SnakeCollisionSystem.hpp"
#include "snake/system/SnakeInputSystem.hpp"
#include "snake/system/SnakeMovementSystem.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <random>

namespace snake::scene
{
    SnakeScene::SnakeScene(engine::Coordinator& ref,
                           renderer::IRenderer& renderer,
                           unsigned             clientId,
                           SwitchSceneFunction  switchScene)
        : SceneECS(ref, renderer, clientId, switchScene)
        , randomEngine(static_cast<std::mt19937::result_type>(
              std::chrono::high_resolution_clock::now().time_since_epoch().count()))
    {
        inputSystem     = C.GetSystem<SnakeInputSystem>();
        movementSystem  = C.GetSystem<SnakeMovementSystem>();
        collisionSystem = C.GetSystem<SnakeCollisionSystem>();

        resetGame();
    }

    void SnakeScene::loadAssets()
    {
        // No external assets to load for snake game
    }

    void SnakeScene::startScene()
    {
        resetGame();
    }

    void SnakeScene::update(float dt, const std::unordered_map<unsigned, game::core::InputState>& inputs)
    {
        // Advance restart timer
        if (restartTimer > 0.f)
        {
            restartTimer -= dt;
            if (restartTimer < 0.f)
                restartTimer = 0.f;
        }

        // If the game is over, only listen for restart input
        if (gameOver)
        {
            // latch logic for restart
            for (const auto& [id, in] : inputs)
            {
                if (in.shoot && !restartLatch && restartTimer <= 0.f)
                {
                    // perform restart
                    restartLatch = true;
                    gameOver     = false;
                    score        = 0;
                    finalScore   = 0;
                    resetGame();
                    // short grace period to avoid immediate collision after reset
                    restartTimer = 0.25f;
                    break;
                }

                if (!in.shoot)
                    restartLatch = false;
            }

            // Do not proceed with update when game over
            return;
        }

        // Send input to input system
        inputSystem->updateWithLog(dt, inputs);

        // Movement update
        movementSystem->updateWithLog(dt);

        // Collision update
        collisionSystem->updateWithLog(dt);

        // Handle collisions (ignored during restart grace period)
        if (restartTimer <= 0.f && (collisionSystem->wallCollision() || collisionSystem->selfCollision()))
        {
            gameOver   = true;
            finalScore = score;
            return;
        }

        // Spawn food and grow snake if eaten
        if (collisionSystem->foodEaten())
        {
            // Ask movement system to grow by one segment on next update
            movementSystem->addGrowth(1);
            spawnFood();
            score += 1;
        }
    }

    void SnakeScene::render()
    {
        // Draw background and playfield border
        const int   W       = snake::constant::SnakeCells::GRID_WIDTH;
        const int   H       = snake::constant::SnakeCells::GRID_HEIGHT;
        const int   CELL    = snake::constant::SnakeCells::CELL_SIZE;
        const float totalW  = static_cast<float>(W * CELL);
        const float totalH  = static_cast<float>(H * CELL);
        const float centerX = totalW / 2.f;
        const float centerY = totalH / 2.f;

        // Background tint for playfield
        const float halfCell       = static_cast<float>(CELL) / 2.f;
        const float alignedCenterX = centerX + halfCell;
        const float alignedCenterY = centerY + halfCell;
        R.drawRect(alignedCenterX, alignedCenterY, 0.0f, totalW, totalH, 1.0f, BACKGROUND_TINT);

        // Outer border (white)
        R.drawRect(alignedCenterX, alignedCenterY, 0.0f, totalW + 6.f, totalH + 6.f, 1.0f, 0xFFFFFFFFu);

        // Inner border (slightly darker)
        R.drawRect(alignedCenterX, alignedCenterY, 0.0f, totalW + 2.f, totalH + 2.f, 1.0f, 0x141414FFu);

        // Draw all snake segments
        for (auto entity : C.GetEntitiesWithComponent<snake::component::SnakeMetadata>())
        {
            if (!C.HasComponent<game::component::Transform2D>(entity) || !C.HasComponent<game::component::Sprite>(entity))
                continue;

            auto& t = C.GetComponent<game::component::Transform2D>(entity);
            auto& s = C.GetComponent<game::component::Sprite>(entity);

            R.drawRect(t.x, t.y, 0.0f, s.w, s.h, s.scale, s.rgba);
        }

        // Draw food
        if (hasFood && C.HasComponent<snake::component::FoodTag>(foodEntity))
        {
            auto& t = C.GetComponent<game::component::Transform2D>(foodEntity);
            auto& s = C.GetComponent<game::component::Sprite>(foodEntity);
            R.drawRect(t.x, t.y, 0.0f, s.w, s.h, s.scale, s.rgba);
        }

        char buffer[64];
        std::snprintf(buffer, sizeof(buffer), "Score: %d", score);
        R.drawText(buffer, 40.f, 30.f, 36, renderer::Color(255, 255, 255));

        // If the game is over, draw an overlay with final score and restart hint
        if (gameOver)
        {
            // Semi-transparent dark overlay
            R.drawRect(alignedCenterX, alignedCenterY, 0.0f, totalW - 80.f, totalH - 160.f, 1.0f, 0x000000C8u);

            char msg[128];
            std::snprintf(msg, sizeof(msg), "Game Over");
            R.drawText(msg, centerX - 160.f, centerY - 60.f, 48, renderer::Color(255, 50, 50));

            char scoreMsg[128];
            std::snprintf(scoreMsg, sizeof(scoreMsg), "Final Score: %d", finalScore);
            R.drawText(scoreMsg, centerX - 120.f, centerY, 36, renderer::Color(255, 255, 255));

            const char hint[] = "Press SPACE to restart";
            if (R.isControllerConnected())
                std::snprintf(const_cast<char*>(hint), sizeof(hint), "Press A to restart");
            R.drawText(hint, centerX - 160.f, centerY + 60.f, 28, renderer::Color(200, 200, 200));
        }
    }

    void SnakeScene::resetGame()
    {
        // Destroy old entities
        for (auto entity : C.GetEntitiesWithComponent<snake::component::SnakeMetadata>())
            C.DestroyEntity(entity);

        if (hasFood)
            C.DestroyEntity(foodEntity);
        hasFood = false;

        // Create initial snake
        const int cx = snake::constant::SnakeCells::GRID_WIDTH / 2;
        const int cy = snake::constant::SnakeCells::GRID_HEIGHT / 2;

        for (int i = 0; i < 5; ++i)
        {
            snake::component::GridPosition pos{cx - i, cy};

            auto segment = C.CreateEntity();

            // Add components
            C.AddComponent(segment, pos);
            C.AddComponent(segment, game::component::Sprite{
                                        snake::constant::SnakeCells::CELL_SIZE - 4,
                                        snake::constant::SnakeCells::CELL_SIZE - 4,
                                        snake::constant::SnakeColors::SNAKE_COLOR});
            C.AddComponent(segment, snake::component::SnakeMetadata{
                                        static_cast<std::size_t>(i), // order
                                        i == 0,                      // isHead = true for first
                                        snake::component::Direction::Right,
                                        snake::component::Direction::Right});
            C.AddComponent(segment, game::component::Transform2D{
                                        pos.x * snake::constant::SnakeCells::CELL_SIZE + snake::constant::SnakeCells::CELL_SIZE / 2.f,
                                        pos.y * snake::constant::SnakeCells::CELL_SIZE + snake::constant::SnakeCells::CELL_SIZE / 2.f,
                                        0.f});
        }

        spawnFood();

        // Clear any pending input directions so a held key doesn't immediately
        // apply after a reset and cause unexpected movement/collisions.
        if (inputSystem)
            inputSystem->pendingDirs.clear();

        // Reset movement system internal state (timers/growth)
        if (movementSystem)
            movementSystem->resetState();
    }

    void SnakeScene::spawnFood()
    {
        // If a food entity already exists, remove it first so the new
        // food can be created in a different cell immediately.
        if (hasFood)
        {
            if (C.HasComponent<snake::component::FoodTag>(foodEntity))
                C.DestroyEntity(foodEntity);
            hasFood = false;
        }

        snake::component::GridPosition pos = pickRandomFreeCell();

        // Create a new food entity at the selected free cell.
        foodEntity = C.CreateEntity();
        C.AddComponent(foodEntity, game::component::Transform2D{pos.x * snake::constant::SnakeCells::CELL_SIZE + snake::constant::SnakeCells::CELL_SIZE / 2.f,
                                                                pos.y * snake::constant::SnakeCells::CELL_SIZE + snake::constant::SnakeCells::CELL_SIZE / 2.f, 0.f});
        C.AddComponent(foodEntity, snake::component::GridPosition{pos.x, pos.y});
        C.AddComponent(foodEntity, game::component::Sprite{snake::constant::SnakeCells::CELL_SIZE - 8, snake::constant::SnakeCells::CELL_SIZE - 8, snake::constant::SnakeColors::FOOD_COLOR});
        C.AddComponent(foodEntity, snake::component::FoodTag{});
        hasFood = true;
    }

    snake::component::GridPosition SnakeScene::pickRandomFreeCell()
    {
        const int W = snake::constant::SnakeCells::GRID_WIDTH;
        const int H = snake::constant::SnakeCells::GRID_HEIGHT;

        // Build an occupied map in O(entities) and then scan in O(cells).
        std::vector<char> occupied(W * H, 0);
        for (auto entity : C.GetEntitiesWithComponent<snake::component::SnakeMetadata>())
        {
            auto& gp = C.GetComponent<snake::component::GridPosition>(entity);
            if (gp.x >= 0 && gp.x < W && gp.y >= 0 && gp.y < H)
                occupied[gp.y * W + gp.x] = 1;
        }

        std::vector<snake::component::GridPosition> freeCells;
        freeCells.reserve(W * H);
        for (int y = 0; y < H; ++y)
            for (int x = 0; x < W; ++x)
                if (!occupied[y * W + x])
                    freeCells.push_back({x, y});

        if (freeCells.empty())
            return {W / 2, H / 2};

        std::uniform_int_distribution<std::size_t> dist(0, freeCells.size() - 1);
        return freeCells[dist(randomEngine)];
    }
} // namespace snake::scene
