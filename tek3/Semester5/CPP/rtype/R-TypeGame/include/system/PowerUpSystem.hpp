/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PowerUpSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "engine/ComponentUtils.hpp"
#include "game/component/IComponents.hpp"

#include <algorithm>
#include <cmath>
#include <optional>
#include <vector>

/**
 * Power-up system: handles pick-ups and active power-up timers
 */
struct PowerUpSystem : public engine::ASystem<PowerUpSystem>
{
    engine::Coordinator* C;

    explicit PowerUpSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    void updateImpl(float dt)
    {
    auto players = C->GetEntitiesWithComponent<game::component::PlayerTag>();
    std::unordered_set<engine::Entity> consumed;

        for (auto powerUp : mEntities)
        {
            // Skip if already consumed
            if (!consumed.empty() && consumed.find(powerUp) != consumed.end())
                continue;

            for (auto player : players)
            {
                if (engine::ComponentUtils::areEntityColliding(*C, player, powerUp))
                {
                    applyPowerUp(player, C->GetComponent<game::component::PowerUp>(powerUp));
                    consumed.insert(powerUp);
                    break;
                }
            }
        }

        for (auto entity : consumed)
        {
            C->DestroyEntity(entity);
        }

        for (auto player : players)
        {
            auto& tag = C->GetComponent<game::component::PlayerTag>(player);
            if (tag.speedBoostTimer > 0.f)
            {
                tag.speedBoostTimer = std::max(0.f, tag.speedBoostTimer - dt);
                if (tag.speedBoostTimer <= 0.f)
                {
                    tag.speedMultiplier = 1.f;
                }
            }
            if (tag.doubleShotTimer > 0.f)
            {
                tag.doubleShotTimer = std::max(0.f, tag.doubleShotTimer - dt);
                if (tag.doubleShotTimer <= 0.f)
                {
                    tag.doubleShot = false;
                }
            }
        }
    }

    static void spawnPowerUp(engine::Coordinator* coordinator, int type, int x, int y)
    {
        engine::Entity powerUp = coordinator->CreateEntity();
        coordinator->AddComponent(powerUp, game::component::Transform2D{static_cast<float>(x), static_cast<float>(y), 0.f});
        coordinator->AddComponent(powerUp, game::component::SpriteLayer{5});

        if (type == 0) // SPEED_BOOST
        {
            coordinator->AddComponent(powerUp, game::component::SpriteConfig{"assets/sprites/powerups/speed_power_up.cfg"});
            coordinator->AddComponent(powerUp, game::component::Velocity{ -100.f, 0.f });
            coordinator->AddComponent(powerUp, game::component::PowerUp{
                                             game::component::PowerUp::Type::SPEED_BOOST, 1.5f, 5.f});
        }
        else if (type == 1) // DOUBLE_SHOT
        {
            coordinator->AddComponent(powerUp, game::component::SpriteConfig{"assets/sprites/powerups/double_shot_power_up.cfg"});
            coordinator->AddComponent(powerUp, game::component::Velocity{ -100.f, 0.f });
            coordinator->AddComponent(powerUp, game::component::PowerUp{
                                             game::component::PowerUp::Type::DOUBLE_SHOT, 1.f, 5.f});
        }
    }

  private:
    void applyPowerUp(engine::Entity player, const game::component::PowerUp& powerUp)
    {
        auto& tag = C->GetComponent<game::component::PlayerTag>(player);

        switch (powerUp.type)
        {
            case game::component::PowerUp::Type::SPEED_BOOST: {
                float targetMultiplier = (powerUp.value < 1.f) ? 1.f : powerUp.value;
                tag.speedMultiplier    = targetMultiplier;
                tag.speedBoostTimer    = powerUp.duration;
                if (tag.speedBoostTimer <= 0.f)
                {
                    tag.speedMultiplier = 1.f;
                }
                break;
            }
            case game::component::PowerUp::Type::DOUBLE_SHOT: {
                tag.doubleShot = true;
                tag.doubleShotTimer = powerUp.duration;
                if (tag.doubleShotTimer <= 0.f)
                {
                    tag.doubleShot = false;
                }
                break;
            }
        }
    }
};
