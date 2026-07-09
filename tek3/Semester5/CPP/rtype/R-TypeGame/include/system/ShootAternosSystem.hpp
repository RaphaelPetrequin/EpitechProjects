/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ShootAternosSystem
*/

#pragma once

#include "constant/SpinningConfig.hpp"
#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "engine/event/TriPointEnemySpawnEvent.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "game/component/IComponents.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

/**
 * ShootAternosSystem: spawns Spinning enemies based on boss animation frames
 */
struct ShootAternosSystem : public engine::ASystem<ShootAternosSystem>
{
    struct ShotOrigin
    {
        float x{0.f}; //!< Offset or absolute X coordinate
        float y{0.f}; //!< Offset or absolute Y coordinate
        bool  relative{true};
        bool  hasControl{false};
        float controlX{0.f};
        float controlY{0.f};
        bool  controlRelative{true};
    };

    engine::Coordinator* C;

    std::unordered_map<engine::Entity, int>                                              lastFrameByEntity;
    std::unordered_map<engine::Entity, std::vector<ShotOrigin>>                          defaultOrigins;
    std::unordered_map<engine::Entity, std::unordered_map<int, std::vector<ShotOrigin>>> frameSpecificOrigins;
    std::unordered_map<engine::Entity, bool>                                             firedThisLoop;
    std::vector<int>                                                                     shootingFrames{0, 2};

    static constexpr float SPINNING_SPEED         = -150.f;
    static constexpr float SPLINE_TRAVEL_TIME     = 2.0f;
    static constexpr float CONTROL_POINT_OFFSET_X = -350.0f;
    static constexpr float CONTROL_POINT_OFFSET_Y = -150.0f;
    static constexpr float SCREEN_HEIGHT          = 1080.0f;
    static constexpr float SCREEN_LEFT_TARGET_X   = 120.0f;

    engine::eventBus::EventBusPtr serverEventBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::SERVER_EVENT_BUS);

    explicit ShootAternosSystem(engine::Coordinator& ref)
        : C(&ref)
        , randomEngine(std::random_device{}())
    { }

    void setShootingFrames(const std::vector<int>& frames)
    {
        shootingFrames = frames;
    }

    void setShotOrigins(engine::Entity entity, const std::vector<ShotOrigin>& origins)
    {
        defaultOrigins[entity] = origins;
    }

    void setShotOriginsForFrame(engine::Entity entity, int frame, const std::vector<ShotOrigin>& origins)
    {
        frameSpecificOrigins[entity][frame] = origins;
    }

    void addShotOrigin(engine::Entity entity, const ShotOrigin& origin)
    {
        defaultOrigins[entity].push_back(origin);
    }

    void addShotOriginForFrame(engine::Entity entity, int frame, const ShotOrigin& origin)
    {
        frameSpecificOrigins[entity][frame].push_back(origin);
    }

    void clearOrigins(engine::Entity entity)
    {
        defaultOrigins.erase(entity);
        frameSpecificOrigins.erase(entity);
        firedThisLoop.erase(entity);
    }

    void forgetEntity(engine::Entity entity)
    {
        lastFrameByEntity.erase(entity);
        clearOrigins(entity);
    }

    void updateImpl(float /*dt*/)
    {
        for (auto entity : mEntities)
        {
            auto* health = C->TryGetComponent<game::component::Health>(entity);
            if (health != nullptr && health->isDead())
            {
                forgetEntity(entity);
                continue;
            }

            auto* sprite = C->TryGetComponent<game::component::SpriteSheet>(entity);
            if (sprite == nullptr)
            {
                continue;
            }

            int& storedFrame   = lastFrameByEntity[entity];
            int  previousFrame = storedFrame;
            if (previousFrame == sprite->frame)
            {
                continue;
            }

            bool looped = sprite->frame < previousFrame;
            storedFrame = sprite->frame;
            if (looped)
            {
                firedThisLoop[entity] = false;
            }

#ifndef SERVER_MODE
            continue;
#endif
            if (!isShootingFrame(sprite->frame))
            {
                continue;
            }

            bool& fired = firedThisLoop[entity];
            if (fired)
            {
                continue;
            }

            auto origins = gatherOrigins(entity, *sprite);
            if (origins.empty())
            {
                continue;
            }

            auto* transform = C->TryGetComponent<game::component::Transform2D>(entity);
            if (transform == nullptr)
            {
                continue;
            }

            auto target = chooseTargetPoint();
            for (std::size_t originIndex = 0; originIndex < origins.size(); ++originIndex)
            {
                const auto& origin = origins[originIndex];
                int         spawnX = origin.relative ? static_cast<int>(transform->x + origin.x) : static_cast<int>(origin.x);
                int         spawnY = origin.relative ? static_cast<int>(transform->y + origin.y) : static_cast<int>(origin.y);
                spawnSpinning(origin, spawnX, spawnY, originIndex, target);
            }

            fired = true;
        }
    }

  private:
    bool isShootingFrame(int frame) const
    {
        return std::find(shootingFrames.begin(), shootingFrames.end(), frame) != shootingFrames.end();
    }

    std::vector<ShotOrigin> gatherOrigins(engine::Entity entity, const game::component::SpriteSheet& sprite) const
    {
        std::vector<ShotOrigin> origins;

        auto perFrameIt = frameSpecificOrigins.find(entity);
        if (perFrameIt != frameSpecificOrigins.end())
        {
            auto frameIt = perFrameIt->second.find(sprite.frame);
            if (frameIt != perFrameIt->second.end())
            {
                origins = frameIt->second;
            }
        }

        if (origins.empty())
        {
            auto defaultIt = defaultOrigins.find(entity);
            if (defaultIt != defaultOrigins.end())
            {
                origins = defaultIt->second;
            }
        }

        if (origins.empty())
        {
            origins = buildDefaultOrigins(sprite);
        }

        return origins;
    }

    std::vector<ShotOrigin> buildDefaultOrigins(const game::component::SpriteSheet& sprite) const
    {
        std::vector<ShotOrigin> origins;
        if (sprite.rows == 0)
        {
            return origins;
        }

        float frameHeight     = static_cast<float>(sprite.imageH) / static_cast<float>(sprite.rows);
        float halfFrameHeight = frameHeight / 2.f;

        // Fall back to the classic two-barrel pattern (top / bottom)
        origins.push_back(ShotOrigin{-20.f, -halfFrameHeight, true});
        origins.push_back(ShotOrigin{-20.f, halfFrameHeight, true});

        return origins;
    }

    void spawnSpinning(const ShotOrigin& origin, int spawnX, int spawnY, std::size_t originIndex, const std::pair<float, float>& target)
    {
        int  targetX      = static_cast<int>(target.first);
        int  targetY      = static_cast<int>(target.second);
        int  controlX     = static_cast<int>(origin.hasControl
                                                 ? (origin.controlRelative ? spawnX + origin.controlX : origin.controlX)
                                                 : spawnX + CONTROL_POINT_OFFSET_X);
        int  controlY     = static_cast<int>(origin.hasControl
                                                 ? (origin.controlRelative ? spawnY + origin.controlY : origin.controlY)
                                                 : spawnY + CONTROL_POINT_OFFSET_Y);
        auto movementFunc = buildSplineMovement(spawnX, spawnY, controlX, controlY, targetX, targetY);

        engine::Entity enemy = C->CreateEntity();

        C->AddComponent(enemy, game::component::Transform2D{static_cast<float>(spawnX), static_cast<float>(spawnY), 0.f});
        C->AddComponent(enemy, game::component::Velocity{SPINNING_SPEED, 0.f});
        C->AddComponent(enemy, game::component::EnemySpinningTag{});
        C->AddComponent(enemy, game::component::SpriteConfig{constant::SpinningConfig::SPINNING_CONFIG_FILE});
        C->AddComponent(enemy, game::component::EnemyTag{constant::SpinningConfig::SPINNING_DAMAGE, std::abs(SPINNING_SPEED)});
        C->AddComponent(enemy, game::component::TailoredMovement{movementFunc});
        C->AddComponent(enemy, game::component::Health{constant::SpinningConfig::SPINNING_HEALTH});
        C->AddComponent(enemy, game::component::ScoreValue{constant::SpinningConfig::SPINNING_SCORE});

        if (serverEventBus)
        {
            serverEventBus->publish<engine::event::TriPointEnemySpawnEvent>(engine::event::TriPointEnemySpawnEvent{
                static_cast<int>(enemy), // Entity ID
                2,                       // Enemy type (2 for Spinning)
                spawnX,
                spawnY,
                controlX,
                controlY,
                targetX,
                targetY});
        }
    }

    std::pair<float, float> chooseTargetPoint()
    {
        std::vector<engine::Entity> alivePlayers;
        for (auto entity : C->GetEntitiesWithComponent<game::component::PlayerTag>())
        {
            if (C->HasComponent<game::component::Health>(entity))
            {
                const auto& health = C->GetComponent<game::component::Health>(entity);
                if (health.currentHealth > 0)
                {
                    alivePlayers.push_back(entity);
                }
            }
        }

        if (!alivePlayers.empty())
        {
            std::uniform_int_distribution<std::size_t> pick(0, alivePlayers.size() - 1);
            auto                                       chosen    = alivePlayers[pick(randomEngine)];
            const auto&                                transform = C->GetComponent<game::component::Transform2D>(chosen);
            return {transform.x, transform.y};
        }

        return {SCREEN_LEFT_TARGET_X, SCREEN_HEIGHT / 2.0f};
    }

    std::function<void(float, float&, float&)> buildSplineMovement(
        int spawnX,
        int spawnY,
        int controlX,
        int controlY,
        int targetX,
        int targetY) const
    {
        float dirX = 2.0f * (targetX - controlX);
        float dirY = 2.0f * (targetY - controlY);
        float len  = std::hypot(dirX, dirY);
        if (len < 1e-4f)
        {
            dirX = -1.f;
            dirY = 0.f;
            len  = 1.f;
        }
        dirX /= len;
        dirY /= len;
        float speed = std::abs(SPINNING_SPEED);

        return [spawnX, spawnY, controlX, controlY, targetX, targetY, dirX, dirY, speed](float timeElapsed, float& x, float& y) {
            float t = std::min(timeElapsed / SPLINE_TRAVEL_TIME, 1.0f);
            if (t < 1.0f)
            {
                float inv = 1.0f - t;
                x         = inv * inv * spawnX + 2.0f * inv * t * controlX + t * t * targetX;
                y         = inv * inv * spawnY + 2.0f * inv * t * controlY + t * t * targetY;
            }
            else
            {
                x = targetX;
                y = targetY;
            }
        };
    }

    std::mt19937 randomEngine;
};
