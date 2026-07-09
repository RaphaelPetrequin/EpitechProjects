/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PlayerInputSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Assets.hpp"
#include "engine/Coordinator.hpp"
#include "engine/logger/Logger.hpp"
#include "game/audio/Audio.hpp"
#include "game/component/IComponents.hpp"
#include "game/core/InputState.hpp"

#include <chrono>
#include <iostream>
#include <math.h>
#include <unordered_map>

/**
 * Player input system: updates Velocity based on InputState
 */
struct PlayerInputSystem : public engine::ASystem<PlayerInputSystem>
{
    engine::Coordinator* C;

    int cooldownMs = 250;
    // Map of player ID to handle individual cooldowns
    std::unordered_map<int, bool>                                           isChargingMap;
    std::unordered_map<int, bool>                                           wasShootPressedMap;
    std::unordered_map<int, std::chrono::high_resolution_clock::time_point> chargeStartTimeMap;
    std::unordered_map<int, std::chrono::high_resolution_clock::time_point> lastBulletShotTimeMap;

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit PlayerInputSystem(engine::Coordinator& ref)
        : C(&ref)
    {
        for (int i = 0; i < 4; ++i)
        {
            isChargingMap[i]         = false;
            wasShootPressedMap[i]    = false;
            chargeStartTimeMap[i]    = std::chrono::high_resolution_clock::now();
            lastBulletShotTimeMap[i] = std::chrono::high_resolution_clock::now() - std::chrono::milliseconds(cooldownMs);
        }
    }

    /**
     * Update implementation: updates Velocity based on InputState
     * @param dt Delta time since last update
     * @param in Current input state
     */
    void updateImpl(float dt, const std::unordered_map<unsigned, game::core::InputState>& in)
    {
        for (auto e : mEntities)
        {
            auto& player = C->GetComponent<game::component::PlayerTag>(e);
            if (in.find(player.id) == in.end())
            {
                continue; // Skip if player ID is invalid or input not found
            }
            auto& v = C->GetComponent<game::component::Velocity>(e);

            game::core::InputState                          currentInput       = in.at(player.id);
            bool&                                           wasShootPressed    = this->wasShootPressedMap[player.id];
            bool&                                           isCharging         = this->isChargingMap[player.id];
            auto&                                           lastBulletShotTime = this->lastBulletShotTimeMap[player.id];
            std::chrono::high_resolution_clock::time_point& chargeStartTime    = this->chargeStartTimeMap[player.id];

            int xAxis = (currentInput.right - currentInput.left);
            int yAxis = (currentInput.down - currentInput.up);

            float length        = std::sqrt(static_cast<float>(std::abs(xAxis) + std::abs(yAxis)));
            float speedModifier = (player.speedMultiplier < 1.f) ? 1.f : player.speedMultiplier;
            float speed         = 300.f * speedModifier;

            if (length > 0.f)
            {
                v.vx = (xAxis / length) * speed;
                v.vy = (yAxis / length) * speed;
            }
            else
            {
                v.vx = 0.f;
                v.vy = 0.f;
            }

            // Handle charging system
            if (currentInput.shoot && !wasShootPressed && !isCharging)
            {
                // Start charging when shoot button is first pressed
                chargeStartTime = std::chrono::high_resolution_clock::now();
                isCharging      = true;
            }
            else if (!currentInput.shoot && wasShootPressed && isCharging)
            {
                // Shoot when button is released
                auto now            = std::chrono::high_resolution_clock::now();
                auto chargeDuration = std::chrono::duration_cast<std::chrono::milliseconds>(now - chargeStartTime).count();

                // Calculate charge level (every 500ms = 1 level)
                game::component::PlayerBulletTag::Type chargeLevel = calculateChargeLevel(chargeDuration);
                if (chargeLevel == game::component::PlayerBulletTag::CHARGED_0)
                {
                    // Apply cooldown only for level 0 shots
                    if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastBulletShotTime).count() >= cooldownMs)
                    {
                        createBullet(e, chargeLevel);
                        lastBulletShotTime = now;
                    }
                }
                else
                {
                    // Charged shots ignore cooldown
                    createBullet(e, chargeLevel);
                    lastBulletShotTime = now;
                }
                isCharging = false;
            }
            wasShootPressed = currentInput.shoot;
        }
    }

  private:
    /**
     * Calculate the charge level based on the charge duration
     * @param chargeDurationMs Charge duration in milliseconds
     * @return Corresponding charge level
     */
    game::component::PlayerBulletTag::Type calculateChargeLevel(int64_t chargeDurationMs)
    {
        if (chargeDurationMs < 500)
            return game::component::PlayerBulletTag::CHARGED_0;
        else if (chargeDurationMs < 1000)
            return game::component::PlayerBulletTag::CHARGED_1;
        else if (chargeDurationMs < 1500)
            return game::component::PlayerBulletTag::CHARGED_2;
        else
            return game::component::PlayerBulletTag::CHARGED_3; // Max charge level
    }

    /**
     * Create a bullet entity with the specified charge level
     * @param playerEntity The player entity shooting the bullet
     * @param chargeLevel The charge level of the bullet
     */
    void createBullet(engine::Entity playerEntity, game::component::PlayerBulletTag::Type chargeLevel)
    {
        game::audio::playShot();
        auto&          playerCoord = C->GetComponent<game::component::Transform2D>(playerEntity);
        auto&          playerConfig  = C->GetComponent<game::component::PlayerTag>(playerEntity);

        // Different bullet properties based on charge level
        float       bulletSpeed  = getBulletSpeed(chargeLevel);
        float       bulletOffset = getBulletOffset(chargeLevel);
        std::string bulletSprite = getBulletSprite(chargeLevel);

        if (playerConfig.doubleShot)
        {
            engine::Entity bullet      = C->CreateEntity();
            C->AddComponent(bullet, game::component::Transform2D{playerCoord.x + bulletOffset, playerCoord.y - 20, 0.f});
            C->AddComponent(bullet, game::component::Velocity{bulletSpeed, 0.f});
            C->AddComponent(bullet, game::component::SpriteConfig{bulletSprite});
            C->AddComponent(bullet, game::component::PlayerBulletTag{chargeLevel});
            C->AddComponent(bullet, game::component::BulletTag{});

            engine::Entity bullet2    = C->CreateEntity();
            C->AddComponent(bullet2, game::component::Transform2D{playerCoord.x + bulletOffset, playerCoord.y + 20, 0.f});
            C->AddComponent(bullet2, game::component::Velocity{bulletSpeed, 0.f});
            C->AddComponent(bullet2, game::component::SpriteConfig{bulletSprite});
            C->AddComponent(bullet2, game::component::PlayerBulletTag{chargeLevel});
            C->AddComponent(bullet2, game::component::BulletTag{});
        } else {    
            engine::Entity bullet      = C->CreateEntity();
            C->AddComponent(bullet, game::component::Transform2D{playerCoord.x + bulletOffset, playerCoord.y, 0.f});
            C->AddComponent(bullet, game::component::Velocity{bulletSpeed, 0.f});
            C->AddComponent(bullet, game::component::SpriteConfig{bulletSprite});
            C->AddComponent(bullet, game::component::PlayerBulletTag{chargeLevel});
            C->AddComponent(bullet, game::component::BulletTag{});
        }
    }

    /**
     * Get bullet speed based on charge level
     * @param chargeLevel The charge level of the bullet
     * @return Speed of the bullet
     */
    float getBulletSpeed(game::component::PlayerBulletTag::Type chargeLevel)
    {
        switch (chargeLevel)
        {
            case game::component::PlayerBulletTag::CHARGED_0:
                return 400.f;
            case game::component::PlayerBulletTag::CHARGED_1:
                return 500.f;
            case game::component::PlayerBulletTag::CHARGED_2:
                return 600.f;
            case game::component::PlayerBulletTag::CHARGED_3:
                return 700.f;
            default:
                return 400.f;
        }
    }

    /**
     * Get bullet offset based on charge level
     * @param chargeLevel The charge level of the bullet
     * @return Offset from player position to spawn the bullet
     */
    float getBulletOffset(game::component::PlayerBulletTag::Type chargeLevel)
    {
        switch (chargeLevel)
        {
            case game::component::PlayerBulletTag::CHARGED_0:
                return 20.f;
            case game::component::PlayerBulletTag::CHARGED_1:
                return 25.f;
            case game::component::PlayerBulletTag::CHARGED_2:
                return 30.f;
            case game::component::PlayerBulletTag::CHARGED_3:
                return 35.f;
            default:
                return 20.f;
        }
    }

    /**
     * Get bullet sprite path based on charge level
     * @param chargeLevel The charge level of the bullet
     * @return Path to the sprite configuration file
     */
    std::string getBulletSprite(game::component::PlayerBulletTag::Type chargeLevel)
    {
        switch (chargeLevel)
        {
            case game::component::PlayerBulletTag::CHARGED_0:
                return "assets/sprites/projectiles/charged_0.cfg";
            case game::component::PlayerBulletTag::CHARGED_1:
                return "assets/sprites/projectiles/charged_1.cfg";
            case game::component::PlayerBulletTag::CHARGED_2:
                return "assets/sprites/projectiles/charged_2.cfg";
            case game::component::PlayerBulletTag::CHARGED_3:
                return "assets/sprites/projectiles/charged_3.cfg";
            default:
                return "assets/sprites/projectiles/charged_0.cfg";
        }
    }
};
