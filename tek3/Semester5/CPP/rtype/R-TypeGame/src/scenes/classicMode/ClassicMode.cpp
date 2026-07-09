/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClassicMode
*/

#include "ClassicMode.hpp"

#include <fstream>
#include <map>
#include <sstream>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#include "constant/PlayerSprite.hpp"
#include "config/ConfigLoader.hpp"
#include "system/EnemySpawnerSystem.hpp"
#include "system/HealthSystem.hpp"
#include "system/ScoreSystem.hpp"
#include "system/TailoredMovementSystem.hpp"
#include "config/RuntimeConfig.hpp"

namespace classicMode
{
    /**
     * Game constructor: register components, systems, signatures, create entities
     * @param ref Reference to the engine coordinator
     * @param renderer Reference to the renderer
     */
    ClassicMode::ClassicMode(engine::Coordinator& ref, renderer::IRenderer& renderer, int clientId, IScene::SwitchSceneFunction switchScene)
        : SceneECS(ref, renderer, clientId, switchScene)
        , chargeBar(960.0f - 175.0f, 1080.0f - 100.0f, 350.0f, 35.0f)
        , scoreDisplay(1920.0f - 470.0f, 1080.0f - 100.0f, 350.0f, 35.0f)
        , stageDisplay(120.0f, 1080.0f - 100.0f, 350.0f, 35.0f)
        , currentGamePhase(ui::GamePhase::TRAVEL)
        , bossPhaseScoreThreshold(500)
    {
    }

    void ClassicMode::startScene()
    {
        getGameSystems();
        createGameEntities();

        if (gameOverSystem)
            gameOverSystem->resetGameOver();

        stageDisplay.setStageName("CLASSIC");
        stageDisplay.setPhase(ui::GamePhase::TRAVEL);
        stageDisplay.setBossName("ATERNOS");

        // Load accessibility config once at startup
        loadAccessibilityConfig();

        // Subscribe to accessibility config change events on the "global" bus
        auto globalBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::GLOBAL_EVENT_BUS);
        globalBus->subscribe<game::events::AccessibilityConfigChangedEvent>(
            [this](const game::events::AccessibilityConfigChangedEvent& event) {
                onAccessibilityConfigChanged(event);
            }
        );
    }

    void ClassicMode::loadAssets()
    {
#ifdef _WIN32
        FILE* file;
        fopen_s(&file, "assets/sceneConfig/ClassicMode_config_list.cfg", "r");
#else
        FILE* file = std::fopen("assets/sceneConfig/ClassicMode_config_list.cfg", "r");
#endif
        if (!file)
        {
            LOG_ERROR("Failed to open ClassicMode_config_list.cfg");
            return;
        }
        char buffer[256];
        while (std::fgets(buffer, sizeof(buffer), file))
        {
            std::string line(buffer);
            line.erase(line.find_last_not_of(" \n\r\t") + 1); // Trim trailing whitespace
            if (!line.empty() && line[0] != '#')
            {
                LOG_INFO_TO_PERF_FILE("[CACHE_ASSET]:" + line);
                engine::Assets::loadSpriteSheetCfg(line);
            }
        }
        loader->updateImpl();
    }

    /**
     * Get all game-specific systems
     */
    void ClassicMode::getGameSystems()
    {
        input                 = C.GetSystem<PlayerInputSystem>();
        movement              = C.GetSystem<MovementSystem>();
        tailoredMovement      = C.GetSystem<TailoredMovementSystem>();
        spriteView            = C.GetSystem<SpriteRenderSystem>();
        anim                  = C.GetSystem<AnimationSystem>();
        obstacleCollisionSystem = C.GetSystem<ObstacleCollisionSystem>();
        loader                = C.GetSystem<SpriteConfigLoaderSystem>();
        backgroundSystem      = C.GetSystem<BackgroundSystem>();
        bulletSystem          = C.GetSystem<BulletSystem>();
        enemySpawnerSystem    = C.GetSystem<EnemySpawnerSystem>();
        cleanupSystem         = C.GetSystem<CleanupSystem>();
        healthSystem          = C.GetSystem<HealthSystem>();
        blitzcrankShootSystem = C.GetSystem<ShootBlitzcrankSystem>();
        scoreSystem           = C.GetSystem<ScoreSystem>();
        bossSpawnerSystem     = C.GetSystem<BossSpawnerSystem>();
        gameOverSystem        = C.GetSystem<GameOverSystem>();
        aternosShootSystem    = C.GetSystem<ShootAternosSystem>();
        powerUpSystem         = C.GetSystem<PowerUpSystem>();
        bossBulletSystem      = C.GetSystem<BossBulletSystem>();
    }

    /**
     * Create all game-specific entities
     */
    void ClassicMode::createGameEntities()
    {
        reloadBackgrounds();

        engine::Entity scoreEntity = C.CreateEntity();
        C.AddComponent(scoreEntity, game::component::Score{0, 0});
    }

    /**
     * Reload background layers based on accessibility settings
     */
    void ClassicMode::reloadBackgrounds()
    {
        // Clean up old backgrounds
        for (auto& bg : backgroundLayers) {
            C.DestroyEntity(bg);
        }
        backgroundLayers.clear();

        // Use cached config instead of reloading file
        std::string suffix = "";
        if (cachedColorblindMode == 1) suffix = "_d";
        else if (cachedColorblindMode == 2) suffix = "_p";
        else if (cachedColorblindMode == 3) suffix = "_t";

        backgroundLayers.push_back(C.CreateEntity());
        C.AddComponent(backgroundLayers.back(), game::component::Transform2D{960.f, 540.f, 0.f});
        C.AddComponent(backgroundLayers.back(), game::component::BackgroundTag{});
        C.AddComponent(backgroundLayers.back(), game::component::SpriteConfig{"assets/background/nebula/nebulabottom" + suffix + ".cfg"});

        backgroundLayers.push_back(C.CreateEntity());
        C.AddComponent(backgroundLayers.back(), game::component::Transform2D{960.f, 540.f, 0.f});
        C.AddComponent(backgroundLayers.back(), game::component::BackgroundTag{});
        C.AddComponent(backgroundLayers.back(), game::component::SpriteConfig{"assets/background/star/bg_stars.cfg"});
    }

    /**
     * Load accessibility configuration once at startup
     */
    void ClassicMode::loadAccessibilityConfig()
    {
        game::config::ConfigLoader accessibilityConfig("config/accessibility.cfg");
        accessibilityConfig.load();
        cachedColorblindMode = accessibilityConfig.getInt("ColorblindModeIndex", 0);
        cachedRemoveBackground = accessibilityConfig.getBool("removeBackground", false);
        cachedFreezeBackground = accessibilityConfig.getBool("freezeEnabled", false);
        lastColorblindMode = cachedColorblindMode;
    }

    /**
     * Handle accessibility configuration change events
     * @param event The accessibility config changed event
     */
    void ClassicMode::onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event)
    {
        bool colorblindModeChanged = (event.colorblindModeIndex != cachedColorblindMode);
        cachedColorblindMode = event.colorblindModeIndex;
        cachedRemoveBackground = event.removeBackground;
        cachedFreezeBackground = event.freezeEnabled;

        if (colorblindModeChanged && sceneWasRendered) {
            reloadBackgrounds();
        }
    }

    /**
     * Add a player entity by ID
     * @param id Player entity ID
     * @param x Initial X position
     * @param y Initial Y position
     */
    void ClassicMode::addPlayer(int id, int x, int y)
    {
        LOG_INFO_TO_FILE("Adding player with ID: " +  std::to_string(id) + " at position (" + std::to_string(x) + ", " + std::to_string(y) + ")");
        engine::Entity player = C.CreateEntity();
        C.AddComponent(player, game::component::Transform2D{static_cast<float>(x), static_cast<float>(y), 0.f});
        C.AddComponent(player, game::component::Velocity{0.f, 0.f});
        C.AddComponent(player, game::component::PlayerTag{id});
        C.AddComponent(player, game::component::Health{game::config::RuntimeConfig::getPlayerLives()});

        // Load player sprite based on clientId
        const auto& playerSpriteView = constant::playerSprite::PLAYERS_SPRITES[id - 1]; // id starts at 1
        std::string playerSpriteCfg(playerSpriteView.data(), playerSpriteView.size());
        C.AddComponent(player, game::component::SpriteConfig{playerSpriteCfg});
        players[id] = player;
    }

    /**
     * Remove a player entity by ID
     * @param id Player entity ID
     */
    void ClassicMode::removePlayer(int id)
    {
        if (id < 0 || players.find(id) == players.end())
            return;
        engine::Entity player = players[id];
        C.DestroyEntity(player);
        players.erase(id);
    }

    /**
     * Add an enemy entity by ID and type
     * @param id Enemy entity ID
     * @param type Enemy type (for different behaviors)
     * @param x Initial X position
     * @param y Initial Y position
     * @param frequence Frequency parameter for tailored movement
     * @param amplification Amplification parameter for tailored movement
     * @param phase Phase parameter for tailored movement
     * @param movementType Movement type (0: sine wave, 1: cosine wave
     */
    void ClassicMode::addEnemy(int id, int type, int x, int y, float frequence, float amplification, float phase, int movementType)
    {
        if (id < 0)
            return;
        enemySpawnerSystem->manuallyAddEnemy(ScenesEnum::ClassicMode, type, x, y, frequence, amplification, phase, movementType);
    }

    /**
     * Add a power-up entity of a given type at specified position
     * @param type Power-up type (0: speed boost, 1: double shot)
     * @param x Initial X position
     * @param y Initial Y position
     */
    void ClassicMode::addPowerUp(int type, int x, int y)
    {
        PowerUpSystem::spawnPowerUp(&C, type, x, y);        
    }

    /**
     * Add a tri-point enemy entity by ID and type
     * @param id Enemy entity ID
     * @param type Enemy type (for different behaviors)
     * @param x Initial X position
     * @param y Initial Y position
     * @param controlX Control point X position
     * @param controlY Control point Y position
     * @param targetX Target point X position
     * @param targetY Target point Y position
     */
    void ClassicMode::addTriPointEnemy(int id, int type, int x, int y, int controlX, int controlY, int targetX, int targetY)
    {
        if (id < 0)
            return;
        enemySpawnerSystem->manuallyAddTriPointEnemy(ScenesEnum::ClassicMode, type, x, y, controlX, controlY, targetX, targetY);
    }

    /**
     * Get the position of a player entity by ID
     * @param id Player entity ID
     * @return A tuple containing the X and Y position of the player, or (-1, -1) if not found
     */
    std::tuple<int, int> ClassicMode::getPlayerPosition(int id) const
    {
        if (id < 0 || players.find(id) == players.end())
            return std::make_tuple(-1, -1);
        engine::Entity player = players.at(id);
        if (!C.HasComponent<game::component::Transform2D>(player))
            return std::make_tuple(-1, -1);
        const auto& transform = C.GetComponent<game::component::Transform2D>(player);
        return std::make_tuple(static_cast<int>(transform.x), static_cast<int>(transform.y));
    }

    /**
     * Change the position of a player entity by ID
     * @param id Player entity ID
     * @param x New X position
     * @param y New Y position
     */
    void ClassicMode::setPlayerPosition(int id, int x, int y)
    {
        if (id < 0)
            return;
        LOG_DEBUG_TO_FILE("Setting position of player ID " + std::to_string(id) + " to (" + std::to_string(x) + ", " + std::to_string(y) + ")");
        if (players.find(id) == players.end())
            addPlayer(id, x, y); // If player not found, add them
        LOG_DEBUG_TO_FILE("Player ID " + std::to_string(id) + " exists, updating position.");
        engine::Entity player = players.at(id);
        if (!C.HasComponent<game::component::Transform2D>(player)) {
            players.erase(id);
            LOG_WARNING_TO_FILE("Player ID " + std::to_string(id) + " had no Transform2D component, re-adding player.");
            addPlayer(id, x, y);
        }
        auto& transform = C.GetComponent<game::component::Transform2D>(player);
        transform.x     = static_cast<float>(x);
        transform.y     = static_cast<float>(y);
    }

    /**
     * Update the game state
     * @param dt Delta time since last update
     * @param in Current input state
     */
    void ClassicMode::update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in)
    {
        bool escapeCurrentlyPressed = R.isKeyDown(renderer::Key::Escape) || R.isControllerButtonDown(renderer::ControllerButton::ButtonB);
        if (escapeCurrentlyPressed && !escapeWasPressed)
        {
            if (_switchScene)
                _switchScene(ScenesEnum::MENU);
        }
        escapeWasPressed = escapeCurrentlyPressed;

        if (!players.empty())
        {
            #ifndef SERVER_MODE // Client mode: update charge bar
                auto playerIn = in.find(_clientId);
                if (playerIn != in.end())
                {
                    chargeBar.update(playerIn->second);
                }
            #endif
            input->updateWithLog(dt, in);

            loader->updateWithLog();

            movement->updateWithLog(dt);
            tailoredMovement->updateWithLog(dt);
            powerUpSystem->updateWithLog(dt);
            // if (obstacleCollisionSystem)
            //     obstacleCollisionSystem->updateWithLog(dt);
            gameOverSystem->updateWithLog(dt);

            blitzcrankShootSystem->updateWithLog(dt);
            bulletSystem->updateWithLog(dt);
            healthSystem->updateWithLog(dt);

            if (currentGamePhase == ui::GamePhase::TRAVEL)
            {
                // In server mode, spawn enemies
                #ifdef SERVER_MODE
                    enemySpawnerSystem->updateWithLog(dt, ScenesEnum::ClassicMode);
                #endif
            }
            else if (currentGamePhase == ui::GamePhase::BOSS_FIGHT)
            {
                bossSpawnerSystem->updateWithLog(dt);
                #ifdef SERVER_MODE
                    aternosShootSystem->updateWithLog(dt);
                #endif
                bossBulletSystem->updateWithLog(dt);
            }

            // Use cached accessibility config instead of reloading
            if (!cachedRemoveBackground && !cachedFreezeBackground)
            {
                backgroundSystem->updateWithLog(dt);
            }

            anim->updateWithLog(dt);
            scoreSystem->updateWithLog(dt);
            scoreDisplay.update(&C);
        }

        updateGamePhase(dt);

        cleanupSystem->updateWithLog(dt);
    }

    /**
     * Render the game state
     * @param R Reference to the renderer
     */
    void ClassicMode::render()
    {
        sceneWasRendered = true;

        // Use cached accessibility config instead of reloading
        if (cachedRemoveBackground)
        {
            std::set<engine::Entity> filteredEntities;
            for (auto e : spriteView->mEntities)
            {
                if (!C.HasComponent<game::component::BackgroundTag>(e))
                    filteredEntities.insert(e);
            }
            renderPass.drawSprites(R, filteredEntities);
        }
        else
        {
            renderPass.drawSprites(R, spriteView->mEntities);
        }

// Render UI elements
#ifndef SERVER_MODE
        // Only render charge bar in client mode
        chargeBar.render(R);
#endif
        scoreDisplay.render(R);
        stageDisplay.render(R);
    }

    /**
     * Get the renderer key for a given action name
     * @param actionName Name of the action (e.g., "Move Up")
     * @return Corresponding renderer::Key, or -1 if not found
     */
    renderer::Key ClassicMode::getKeyForAction(const std::string& actionName)
    {
        auto it = keyBindings.find(actionName);
        return (it != keyBindings.end()) ? it->second.key : static_cast<renderer::Key>(-1);
    }

    /**
     * Update the current game phase based on score
     * @param dt Delta time since last update
     */
    void ClassicMode::updateGamePhase(float dt)
    {
        int currentScore = scoreDisplay.getCurrentScore();

        if (currentGamePhase == ui::GamePhase::TRAVEL && currentScore >= bossPhaseScoreThreshold)
        {
            currentGamePhase = ui::GamePhase::BOSS_FIGHT;
            stageDisplay.setPhase(ui::GamePhase::BOSS_FIGHT);
            bossSpawnerSystem->startBossPhase();
        }
    }
} // namespace ClassicMode