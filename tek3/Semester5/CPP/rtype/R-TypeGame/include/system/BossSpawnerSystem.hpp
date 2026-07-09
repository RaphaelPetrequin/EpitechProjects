/*
 ** EPITECH PROJECT, 2025
 ** R-Type
 ** File description:
 ** BossSpawnerSystem
 */

#pragma once

#include "../../src/scenes/ScenesEnum.hpp"
#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "system/ShootAternosSystem.hpp"
#include "config/RuntimeConfig.hpp"
#include "game/component/IComponents.hpp"
#include "system/ShootAternosSystem.hpp"
#include "game/audio/Audio.hpp"

#include <cctype>
#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>

/**
 * Boss system: manages boss phase spawning
 */
struct BossSpawnerSystem : public engine::ASystem<BossSpawnerSystem>
{
    engine::Coordinator* C;

    // Boss phase state
    bool bossPhaseStarted = false;
    bool obstacleSpawned  = false;
    bool bossSpawned      = false;
    bool popupSpawned     = false;
    bool popupFinished    = false;

    // Timing
    float obstacleSpawnDelay = 2.0f;
    float popupDuration      = 3.0f;
    float bossSpawnDelay     = 5.0f;
    float phaseTimer         = 0.0f;

    // Boss positioning
    static constexpr float BOSS_TARGET_X     = 1800.0f;
    static constexpr float BOSS_SPAWN_X      = 2000.0f;
    static constexpr float BOSS_Y            = 540.0f;
    static constexpr float OBSTACLE_TARGET_X = 1920.0f;

    // Popup settings
    static constexpr float       POPUP_X          = 960.0f;
    static constexpr float       POPUP_Y          = 540.0f;
    static constexpr float       BLINK_FREQUENCY  = 6.0f;
    static constexpr const char* SHOT_CONFIG_PATH = "assets/sprites/bosses/aternos/shot_points.cfg";

    // Obstacle positions
    struct ObstaclePosition
    {
        float       x, y;
        std::string configPath;
    };

    std::vector<ObstaclePosition> obstaclePositions =
        {
            {3840.0f, 17.5f, "assets/background/walls/wall_up.cfg"},
            {3840.0f, 1062.5f, "assets/background/walls/wall_down.cfg"},
        };

    explicit BossSpawnerSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    void updateImpl(float dt)
    {
        if (!bossPhaseStarted)
        {
            return;
        }

        phaseTimer += dt;

        // Spawn obstacles first
        if (!obstacleSpawned && phaseTimer >= obstacleSpawnDelay)
        {
            spawnObstacles();
            obstacleSpawned = true;
        }

        // Update popup blinking effect
        if (popupSpawned && !popupFinished)
        {
            updatePopupBlinking(dt);
        }

        // Spawn boss after popup is finished
        if (!bossSpawned && popupFinished && phaseTimer >= bossSpawnDelay)
        {
            spawnBoss();
            bossSpawned = true;
        }
    }

    /**
     * Start the boss phase
     */
    void startBossPhase()
    {
        if (bossPhaseStarted)
        {
            return;
        }

        killAllExistingEnemies();

        bossPhaseStarted = true;
        phaseTimer       = 0.0f;
        obstacleSpawned  = false;
        bossSpawned      = false;
        popupSpawned     = false;
        popupFinished    = false;

        spawnBossPopup();
        popupSpawned = true;
    }

    /**
     * Reset the boss system for next stage
     */
    void reset()
    {
        bossPhaseStarted = false;
        obstacleSpawned  = false;
        bossSpawned      = false;
        popupSpawned     = false;
        popupFinished    = false;
        phaseTimer       = 0.0f;
    }

    /**
     * Check if boss phase is active
     */
    bool isBossPhaseActive() const
    {
        return bossPhaseStarted;
    }

  private:
    engine::Entity bossPopupEntity = 0;

    /**
     * Spawn the boss alert popup
     */
    void spawnBossPopup()
    {
        bossPopupEntity = C->CreateEntity();

        C->AddComponent(bossPopupEntity, game::component::Transform2D{POPUP_X, POPUP_Y, 0.0f});
        C->AddComponent(bossPopupEntity, game::component::SpriteConfig{"assets/popup/boss_alert.cfg"});
        
        // Play boss alert sound
        game::audio::playBossAlert();
    }

    /**
     * Update popup blinking effect
     */
    void updatePopupBlinking(float dt)
    {
        if (bossPopupEntity == 0)
            return;

        float popupElapsedTime = phaseTimer;

        if (popupElapsedTime >= popupDuration)
        {
            C->DestroyEntity(bossPopupEntity);
            bossPopupEntity = 0;
            popupFinished   = true;
            return;
        }

        if (C->HasComponent<game::component::SpriteSheet>(bossPopupEntity))
        {
            auto& spriteSheet = C->GetComponent<game::component::SpriteSheet>(bossPopupEntity);

            float blinkTime       = popupElapsedTime * BLINK_FREQUENCY;
            bool  shouldBeVisible = (static_cast<int>(blinkTime) % 2) == 0;

            if (shouldBeVisible)
            {
                renderer::Color color = renderer::Color::toColor(spriteSheet.rgba);
                color.a               = 255;
                spriteSheet.rgba      = color.toRGBA();
            }
            else
            {
                renderer::Color color = renderer::Color::toColor(spriteSheet.rgba);
                color.a               = 50;
                spriteSheet.rgba      = color.toRGBA();
            }
        }
    }

    /**
     * Spawn obstacle elements for boss phase
     */
    void spawnObstacles()
    {
        for (const auto& obstacle : obstaclePositions)
        {
            engine::Entity obstacleEntity = C->CreateEntity();

            C->AddComponent(obstacleEntity, game::component::Transform2D{obstacle.x, obstacle.y, 0.0f});
            C->AddComponent(obstacleEntity, game::component::Velocity{-480.0f, 0.0f});
            C->AddComponent(obstacleEntity, game::component::SpriteConfig{obstacle.configPath});
            C->AddComponent(obstacleEntity, game::component::ObstacleTag{});

            auto stopMovement = [](float time, float& x, float& y) -> void {
                if (x <= OBSTACLE_TARGET_X)
                {
                    x = OBSTACLE_TARGET_X;
                }
            };

            C->AddComponent(obstacleEntity, game::component::TailoredMovement{stopMovement, 0.0f});
        }
    }

    /**
     * Spawn the boss entity
     */
    void spawnBoss()
    {
        engine::Entity boss = C->CreateEntity();

        C->AddComponent(boss, game::component::Transform2D{BOSS_SPAWN_X, BOSS_Y, -90.0f});
        C->AddComponent(boss, game::component::Velocity{-480.0f, 0.0f});
        C->AddComponent(boss, game::component::SpriteConfig{"assets/sprites/bosses/aternos/aternos.cfg"});
        C->AddComponent(boss, game::component::EnemyTag{});
        C->AddComponent(boss, game::component::Health{game::config::RuntimeConfig::getBossHP()});
        C->AddComponent(boss, game::component::ScoreValue{10000});
        C->AddComponent(boss, game::component::BossTag{});
        C->AddComponent(boss, game::component::AternosTag{});

        auto bossMovement = [](float time, float& x, float& y) -> void {
            if (x <= BOSS_TARGET_X)
            {
                x = BOSS_TARGET_X;
            }
        };

        C->AddComponent(boss, game::component::TailoredMovement{bossMovement, 0.0f});
        applyShotOriginsTo(boss);
    }

    /**
     * Kill all existing enemies by setting their health to 0
     */
    void killAllExistingEnemies()
    {
        auto enemyEntities = C->GetEntitiesWithComponent<game::component::EnemyTag>();

        int killedCount = 0;
        for (auto enemy : enemyEntities)
        {
            if (C->HasComponent<game::component::Health>(enemy))
            {
                auto& health         = C->GetComponent<game::component::Health>(enemy);
                health.currentHealth = 0;
                killedCount++;
            }
        }
    }

    std::vector<ShootAternosSystem::ShotOrigin>                          defaultShotOrigins;
    std::unordered_map<int, std::vector<ShootAternosSystem::ShotOrigin>> perFrameShotOrigins;
    bool                                                                 shotOriginsLoaded = false;

    static std::string trim(std::string s)
    {
        auto notSpace = [](int ch) { return !std::isspace(ch); };
        while (!s.empty() && !notSpace(static_cast<unsigned char>(s.front())))
        {
            s.erase(s.begin());
        }
        while (!s.empty() && !notSpace(static_cast<unsigned char>(s.back())))
        {
            s.pop_back();
        }
        return s;
    }

    static bool parseOriginValue(const std::string& value, float& outX, float& outY)
    {
        auto comma = value.find(',');
        if (comma == std::string::npos)
        {
            return false;
        }
        try
        {
            outX = std::stof(value.substr(0, comma));
            outY = std::stof(value.substr(comma + 1));
            return true;
        }
        catch (...)
        {
            return false;
        }
    }

    void ensureShotOriginsLoaded()
    {
        if (shotOriginsLoaded)
        {
            return;
        }
        shotOriginsLoaded = true;

        std::ifstream file(SHOT_CONFIG_PATH);
        if (!file.is_open())
        {
            return;
        }

        std::string line;
        while (std::getline(file, line))
        {
            line = trim(line);
            if (line.empty() || line[0] == '#')
            {
                continue;
            }

            int   frameIndex      = -1;
            bool  hasOrigin       = false;
            bool  isRelative      = true;
            float originX         = 0.f;
            float originY         = 0.f;
            bool  hasControl      = false;
            bool  controlRelative = true;
            float controlX        = 0.f;
            float controlY        = 0.f;

            std::istringstream iss(line);
            std::string        token;
            while (iss >> token)
            {
                if (token.rfind("frame=", 0) == 0)
                {
                    try
                    {
                        frameIndex = std::stoi(token.substr(6));
                    }
                    catch (...)
                    {
                        frameIndex = -1;
                    }
                }
                else if (token.rfind("relative=", 0) == 0)
                {
                    if (parseOriginValue(token.substr(9), originX, originY))
                    {
                        isRelative = true;
                        hasOrigin  = true;
                    }
                }
                else if (token.rfind("absolute=", 0) == 0)
                {
                    if (parseOriginValue(token.substr(9), originX, originY))
                    {
                        isRelative = false;
                        hasOrigin  = true;
                    }
                }
                else if (token.rfind("control=", 0) == 0)
                {
                    if (parseOriginValue(token.substr(8), controlX, controlY))
                    {
                        hasControl      = true;
                        controlRelative = true;
                    }
                }
                else if (token.rfind("controlAbsolute=", 0) == 0)
                {
                    if (parseOriginValue(token.substr(16), controlX, controlY))
                    {
                        hasControl      = true;
                        controlRelative = false;
                    }
                }
                else if (token.rfind("controlAbs=", 0) == 0)
                {
                    if (parseOriginValue(token.substr(11), controlX, controlY))
                    {
                        hasControl      = true;
                        controlRelative = false;
                    }
                }
            }

            if (!hasOrigin)
            {
                continue;
            }

            ShootAternosSystem::ShotOrigin origin;
            origin.x        = originX;
            origin.y        = originY;
            origin.relative = isRelative;
            if (hasControl)
            {
                origin.hasControl      = true;
                origin.controlRelative = controlRelative;
                origin.controlX        = controlX;
                origin.controlY        = controlY;
            }
            if (frameIndex >= 0)
            {
                perFrameShotOrigins[frameIndex].push_back(origin);
            }
            else
            {
                defaultShotOrigins.push_back(origin);
            }
        }
    }

    void applyShotOriginsTo(engine::Entity boss)
    {
        ensureShotOriginsLoaded();

        auto shootSystem = C->GetSystem<ShootAternosSystem>();
        if (!shootSystem)
        {
            return;
        }

        if (!defaultShotOrigins.empty())
        {
            shootSystem->setShotOrigins(boss, defaultShotOrigins);
        }

        for (const auto& entry : perFrameShotOrigins)
        {
            shootSystem->setShotOriginsForFrame(boss, entry.first, entry.second);
        }
    }
};
