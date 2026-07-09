/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EnemySpawnerSystem
*/

#pragma once

#include "../src/scenes/ScenesEnum.hpp"
#include "constant/BlitzcrankConfig.hpp"
#include "constant/SpinningConfig.hpp"
#include "constant/T6JediConfig.hpp"
#include "engine/ASystem.hpp"
#include "engine/Assets.hpp"
#include "engine/Coordinator.hpp"
#include "engine/event/EnemySpawnEvent.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "game/component/IComponents.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <functional>
#include <iostream>
#include <optional>
#include <random>
#include <utility>

/**
 * Enemy spawner system: spawns enemies at regular intervals
 * Enemies move from right to left and can be destroyed by player bullets
 */
struct EnemySpawnerSystem : public engine::ASystem<EnemySpawnerSystem>
{
    engine::Coordinator* C;

    // Timing for enemy spawning
    std::chrono::high_resolution_clock::time_point lastSpawnTime; // Time when the last enemy was spawned
    float                                          spawnInterval; // seconds between spawns

    // Random number generation for spawn positions
    std::random_device                    rd;            // Random device for seeding
    std::mt19937                          gen;           // Mersenne Twister RNG
    std::uniform_real_distribution<float> yPositionDist; // Distribution for Y spawn position

    // Screen boundaries
    static constexpr float SCREEN_WIDTH               = 1920.f;
    static constexpr float SCREEN_HEIGHT              = 1080.f;
    static constexpr float ENEMY_SPAWN_X              = SCREEN_WIDTH + 50.f; // Spawn off-screen right
    static constexpr float ENEMY_SPEED                = -150.f;              // Move left
    static constexpr float TWO_PI                     = 6.28318530717958647692f;
    static constexpr float SPINNING_SPLINE_DURATION   = 2.0f;
    static constexpr float SPINNING_CONTROL_OFFSET_X  = -350.0f;
    static constexpr float SPINNING_CONTROL_OFFSET_Y  = -150.0f;
    static constexpr float SPINNING_FALLBACK_TARGET_X = 120.0f;

    engine::eventBus::EventBusPtr serverEventBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::SERVER_EVENT_BUS);

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     * @param spawnIntervalSeconds Time interval between enemy spawns in seconds
     */
    explicit EnemySpawnerSystem(engine::Coordinator& ref, float spawnIntervalSeconds = 2.0f)
        : C(&ref)
        , lastSpawnTime(std::chrono::high_resolution_clock::now())
        , spawnInterval(spawnIntervalSeconds)
        , gen(rd())
        , yPositionDist(50.f, SCREEN_HEIGHT - 50.f) // Spawn enemies within screen bounds
    {
    }

    /**
     * Update implementation: checks if it's time to spawn a new enemy
     * @param dt Delta time since last update
     */
    void updateImpl(float /*dt*/, ScenesEnum scene)
    {
        auto now                = std::chrono::high_resolution_clock::now();
        auto timeSinceLastSpawn = std::chrono::duration<float>(now - lastSpawnTime).count();

        // Check if it's time to spawn a new enemy
        if (timeSinceLastSpawn >= spawnInterval)
        {
            spawnEnemy(scene);
            lastSpawnTime = now;
        }
    }

    /**
     * Manually queue the creation of an enemy with the desired parameters.
     * @param scene Scene in which the enemy should appear
     * @param enemyType Identifier of the enemy archetype to spawn
     * @param x Initial X coordinate
     * @param y Initial Y coordinate
     * @param frequence Movement frequency parameter (used for sine movement)
     * @param amplification Movement amplitude parameter
     * @param phase Phase offset for tailored movement
     * @param movementType Pattern selector for tailored movement
     */
    void manuallyAddEnemy(ScenesEnum scene, int enemyType, int x, int y, float frequence, float amplification, float phase, int movementType)
    {
        switch (scene)
        {
            case ScenesEnum::ClassicMode:
            case ScenesEnum::EndlessMode:
            case ScenesEnum::BossMode:
                if (enemyType == 0)
                    manuallySpawnT6Jedi(x, y, frequence, amplification, movementType, phase);
                else if (enemyType == 1)
                    manuallySpawnBlitzcrank(x, y);
                break;
            default:
                break;
        }
    }

    /**
     * Manually queue the creation of a tri-point enemy with the desired parameters.
     * @param scene Scene in which the enemy should appear
     * @param enemyType Identifier of the enemy archetype to spawn
     * @param x Initial X coordinate
     * @param y Initial Y coordinate
     * @param controlX Control point X coordinate
     * @param controlY Control point Y coordinate
     * @param targetX Target point X coordinate
     * @param targetY Target point Y coordinate
     */
    void manuallyAddTriPointEnemy(ScenesEnum scene, int enemyType, int x, int y, int controlX, int controlY, int targetX, int targetY)
    {
        switch (scene)
        {
            case ScenesEnum::ClassicMode:
            case ScenesEnum::EndlessMode:
            case ScenesEnum::BossMode:
                if (enemyType == 2)
                    manuallySpawnSpinning(x, y, controlX, controlY, targetX, targetY);
                break;
            default:
                break;
        }
    }

  private:
    /**
     * Spawn a random enemy type
     */
    void spawnEnemy(ScenesEnum scene)
    {
        switch (scene)
        {
            case ScenesEnum::ClassicMode:
            case ScenesEnum::EndlessMode:
            case ScenesEnum::BossMode:
                spawnerClassicMode();
                break;
            default:
                break;
        }
    }

    /**
     * Spawn an enemy based on type for Stage 1
     * @param enemyType Integer representing the enemy type to spawn
     * @param phase Integer representing the current phase of the game
     */
    void spawnerClassicMode()
    {
        std::uniform_int_distribution<int> enemyTypeDist(0, 1);
        int                                enemyType = enemyTypeDist(gen);

        switch (enemyType)
        {
            case 0:
                spawnT6Jedi();
                break;
            case 1:
                spawnBlitzcrank();
                break;
        }
    }

    /**
     * Spawn a T6Jedi enemy with sine wave movement
     */
    void spawnT6Jedi()
    {
        // Random Y spawn position first
        float spawnY = yPositionDist(gen);

        // Calculate maximum safe amplitude based on spawn position
        float distanceFromTop    = spawnY - 50.f;
        float distanceFromBottom = (SCREEN_HEIGHT - 50.f) - spawnY;
        float maxSafeAmplitude   = std::min(distanceFromTop, distanceFromBottom);

        // Clamp desired amplitude to safe range
        float desiredMaxAmplitude = std::min(300.f, maxSafeAmplitude);
        float desiredMinAmplitude = std::min(100.f, desiredMaxAmplitude);

        std::uniform_real_distribution<float> amplitudeDist(desiredMinAmplitude, desiredMaxAmplitude);
        std::uniform_real_distribution<float> frequencyDist(1.0f, 3.0f);
        float                                 randomAmplitude = amplitudeDist(gen);
        float                                 randomFrequency = frequencyDist(gen);

        // Add TailoredMovement component with a sine wave pattern
        std::uniform_real_distribution<float> phaseOffset(0.f, TWO_PI);
        float                                 randomPhase = phaseOffset(gen);

        std::uniform_int_distribution<int> movementTypeDist(0, 1);
        int                                movementType = movementTypeDist(gen);

        manuallySpawnT6Jedi(static_cast<int>(ENEMY_SPAWN_X), static_cast<int>(spawnY), randomFrequency, randomAmplitude, movementType, randomPhase);
    }

    /**
     * Spawn a T6Jedi enemy at a specific position with provided movement parameters.
     * @param spawnX Initial X position
     * @param spawnY Initial Y position
     * @param frequency Frequency used by the tailored movement pattern
     * @param amplitude Amplitude used by the tailored movement pattern
     * @param movementType Movement pattern selector
     * @param phase Initial phase offset applied to the movement function
     */
    void manuallySpawnT6Jedi(int spawnX, int spawnY, float frequency, float amplitude, int movementType, float phase)
    {
        std::function<void(float, float&, float&)> movementFunc;
        std::cout << "Spawn T6Jedi: x=" << spawnX << " y=" << spawnY
                  << " freq=" << frequency << " amp=" << amplitude
                  << " phase=" << phase << " moveType=" << movementType << std::endl;

        switch (movementType)
        {
            case 0:
                movementFunc = [spawnX, spawnY, phase, amplitude, frequency](float timeElapsed, float& x, float& y) {
                    x                 = spawnX + ENEMY_SPEED * timeElapsed;
                    float oscillation = amplitude * std::sin(timeElapsed * frequency + phase);
                    y                 = spawnY + oscillation; // No clamping needed, amplitude is pre-calculated to be safe
                };
                break;
            case 1:
                movementFunc = [spawnX, spawnY, phase, amplitude, frequency](float timeElapsed, float& x, float& y) {
                    x                        = spawnX + ENEMY_SPEED * timeElapsed;
                    float complexOscillation = amplitude * std::sin(timeElapsed * 3.f + phase) * std::cos(timeElapsed * 1.5f);
                    y                        = spawnY + complexOscillation; // No clamping needed, amplitude is pre-calculated to be safe
                };
                break;
            default:
                LOG_ERROR_TO_FILE("Invalid movement type for T6Jedi: " + std::to_string(movementType));
                return; // Invalid movement type
        }

        int         desiredHealth      = constant::T6JediConfig::T6_JEDI_HEALTH;
        std::string desiredConfigFile  = constant::T6JediConfig::T6_JEDI_CONFIG_FILE;
        int         desiredShootDamage = constant::T6JediConfig::T6_JEDI_DAMAGE;

        // Create new enemy entity
        engine::Entity enemy = C->CreateEntity();

        // Add components to make it a moving enemy
        C->AddComponent(enemy, game::component::Transform2D{static_cast<float>(spawnX), static_cast<float>(spawnY), 0.f});
        C->AddComponent(enemy, game::component::Velocity{ENEMY_SPEED, 0.f});
        C->AddComponent(enemy, game::component::SpriteConfig{desiredConfigFile});
        C->AddComponent(enemy, game::component::EnemyTag{desiredShootDamage, std::abs(ENEMY_SPEED)});
        C->AddComponent(enemy, game::component::EnemyT6JediTag{});
        C->AddComponent(enemy, game::component::TailoredMovement{movementFunc, 0.f, phase, frequency, amplitude, movementType});
        C->AddComponent(enemy, game::component::Health{desiredHealth});
        C->AddComponent(enemy, game::component::ScoreValue{constant::T6JediConfig::T6_JEDI_SCORE});

        #ifdef SERVER_MODE
            // Notify server about new enemy
            serverEventBus->publish<engine::event::EnemySpawnEvent>(engine::event::EnemySpawnEvent{
                static_cast<int>(enemy), // Entity ID
                0,                       // Enemy type (0 for T6Jedi)
                spawnX,
                spawnY,
                frequency,
                amplitude,
                phase,
                movementType});
        #else
            std::cout << "Spawned T6Jedi at (" << spawnX << ", " << spawnY << ")" << std::endl;
        #endif
    }

    /**
     * Spawn a Blitzcrank enemy
     */
    void spawnBlitzcrank()
    {
        // Random Y position
        float spawnY = yPositionDist(gen);
        manuallySpawnBlitzcrank(static_cast<int>(ENEMY_SPAWN_X), static_cast<int>(spawnY));
    }

    /**
     * Spawn a Blitzcrank enemy at the given position.
     * @param spawnX Initial X position
     * @param spawnY Initial Y position
     */
    void manuallySpawnBlitzcrank(int spawnX, int spawnY)
    {
        // Create new enemy entity
        engine::Entity enemy = C->CreateEntity();

        // Straight line movement function
        std::function<void(float, float&, float&)> movementFunc =
            [spawnX, spawnY](float timeElapsed, float& x, float& y) {
                x = spawnX + ENEMY_SPEED * timeElapsed;
                y = static_cast<float>(spawnY); // Keep the same Y position (straight line)
            };

        int         desiredHealth      = constant::BlitzcrankConfig::BLITZCRANK_HEALTH;
        int         desiredShootDamage = constant::BlitzcrankConfig::BLITZCRANK_DAMAGE;
        std::string desiredConfigFile  = constant::BlitzcrankConfig::BLITZCRANK_CONFIG_FILE;

        // Add components to make it a moving enemy
        C->AddComponent(enemy, game::component::Transform2D{static_cast<float>(spawnX), static_cast<float>(spawnY), 0.f});
        C->AddComponent(enemy, game::component::Velocity{ENEMY_SPEED, 0.f}); // Move left
        C->AddComponent(enemy, game::component::EnemyBlitzcrankTag{});
        C->AddComponent(enemy, game::component::SpriteConfig{desiredConfigFile});
        C->AddComponent(enemy, game::component::EnemyTag{desiredShootDamage, std::abs(ENEMY_SPEED)});
        C->AddComponent(enemy, game::component::TailoredMovement{movementFunc});
        C->AddComponent(enemy, game::component::Health{desiredHealth});
        C->AddComponent(enemy, game::component::ScoreValue{constant::BlitzcrankConfig::BLITZCRANK_SCORE});

        // Notify server about new enemy
        #ifdef SERVER_MODE
            serverEventBus->publish<engine::event::EnemySpawnEvent>(engine::event::EnemySpawnEvent{
                static_cast<int>(enemy), // Entity ID
                1,                       // Enemy type (1 for Blitzcrank)
                spawnX,
                spawnY,
                0.f, // Frequency (not used for Blitzcrank)
                0.f, // Amplitude (not used for Blitzcrank)
                0.f, // Phase (not used for Blitzcrank)
                0    // Movement type (not used for Blitzcrank)
            });
        #else
            std::cout << "Spawned Blitzcrank at (" << spawnX << ", " << spawnY << ")" << std::endl;
        #endif
    }

    /**
     * Spawn a Spinning enemy at the given position.
     * @param spawnX Initial X position
     * @param spawnY Initial Y position
     */
    void manuallySpawnSpinning(int spawnX, int spawnY, int point1X, int point1Y, int point2X, int point2Y)
    {
        std::function<void(float, float&, float&)> movementFunc = buildSpinningMovement(
            static_cast<float>(spawnX),
            static_cast<float>(spawnY),
            static_cast<float>(point1X),
            static_cast<float>(point1Y),
            static_cast<float>(point2X),
            static_cast<float>(point2Y));

        engine::Entity enemy = C->CreateEntity();

        C->AddComponent(enemy, game::component::Transform2D{static_cast<float>(spawnX), static_cast<float>(spawnY), 0.f});
        C->AddComponent(enemy, game::component::Velocity{ENEMY_SPEED, 0.f});
        C->AddComponent(enemy, game::component::EnemySpinningTag{});
        C->AddComponent(enemy, game::component::SpriteConfig{constant::SpinningConfig::SPINNING_CONFIG_FILE});
        C->AddComponent(enemy, game::component::EnemyTag{constant::SpinningConfig::SPINNING_DAMAGE, std::abs(ENEMY_SPEED)});
        C->AddComponent(enemy, game::component::TailoredMovement{movementFunc});
        C->AddComponent(enemy, game::component::Health{constant::SpinningConfig::SPINNING_HEALTH});
        C->AddComponent(enemy, game::component::ScoreValue{constant::SpinningConfig::SPINNING_SCORE});
    }

    std::function<void(float, float&, float&)> buildSpinningMovement(
        float spawnX,
        float spawnY,
        float controlX,
        float controlY,
        float targetX,
        float targetY) const
    {
        return [spawnX, spawnY, controlX, controlY, targetX, targetY](float timeElapsed, float& x, float& y) {
            float t = std::min(timeElapsed / SPINNING_SPLINE_DURATION, 1.0f);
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
};
