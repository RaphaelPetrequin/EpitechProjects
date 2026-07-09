/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BossMode
*/

#include "BossMode.hpp"

#include <fstream>
#include <sstream>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#include "constant/PlayerSprite.hpp"
#include "system/HealthSystem.hpp"
#include "system/ScoreSystem.hpp"
#include "config/ConfigLoader.hpp"
#include "system/TailoredMovementSystem.hpp"

namespace bossMode
{
    BossMode::BossMode(engine::Coordinator& ref, renderer::IRenderer& renderer, unsigned clientId, IScene::SwitchSceneFunction switchScene)
        : SceneECS(ref, renderer, clientId, switchScene)
        , chargeBar(960.0f - 175.0f, 1080.0f - 100.0f, 350.0f, 35.0f)
        , scoreDisplay(1920.0f - 470.0f, 1080.0f - 100.0f, 350.0f, 35.0f)
        , stageDisplay(120.0f, 1080.0f - 100.0f, 350.0f, 35.0f)
    {
    }

    void BossMode::startScene()
    {
        getGameSystems();
        createGameEntities();

        if (gameOverSystem)
            gameOverSystem->resetGameOver();

        if (bossSpawnerSystem)
            bossSpawnerSystem->reset();

        stageDisplay.setStageName("BOSS MODE");
        stageDisplay.setPhase(ui::GamePhase::BOSS_FIGHT);
        stageDisplay.setBossName("ATERNOS");

        loadAccessibilityConfig();

        auto globalBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::GLOBAL_EVENT_BUS);
        globalBus->subscribe<game::events::AccessibilityConfigChangedEvent>(
            [this](const game::events::AccessibilityConfigChangedEvent& event) {
                onAccessibilityConfigChanged(event);
            }
        );
    }

    void BossMode::loadAssets()
    {
#ifdef _WIN32
        FILE* file;
        fopen_s(&file, "assets/sceneConfig/BossMode_config_list.cfg", "r");
#else
        FILE* file = std::fopen("assets/sceneConfig/BossMode_config_list.cfg", "r");
#endif
        if (!file)
        {
            LOG_ERROR("Failed to open BossMode_config_list.cfg");
            return;
        }
        char buffer[256];
        while (std::fgets(buffer, sizeof(buffer), file))
        {
            std::string line(buffer);
            line.erase(line.find_last_not_of(" \n\r\t") + 1);
            if (!line.empty() && line[0] != '#')
            {
                LOG_INFO_TO_PERF_FILE("[CACHE_ASSET]:" + line);
                engine::Assets::loadSpriteSheetCfg(line);
            }
        }
        std::fclose(file);
        loader->updateImpl();

        if (bossSpawnerSystem)
            bossSpawnerSystem->reset();
        bossPhaseInitialized = false;
        initializeBossPhase();
    }

    void BossMode::getGameSystems()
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
        cleanupSystem         = C.GetSystem<CleanupSystem>();
        healthSystem          = C.GetSystem<HealthSystem>();
        scoreSystem           = C.GetSystem<ScoreSystem>();
        bossSpawnerSystem     = C.GetSystem<BossSpawnerSystem>();
        gameOverSystem        = C.GetSystem<GameOverSystem>();
        aternosShootSystem    = C.GetSystem<ShootAternosSystem>();
        enemySpawnerSystem    = C.GetSystem<EnemySpawnerSystem>();
        powerUpSystem         = C.GetSystem<PowerUpSystem>();
    }

    void BossMode::createGameEntities()
    {
        reloadBackgrounds();

        engine::Entity scoreEntity = C.CreateEntity();
        C.AddComponent(scoreEntity, game::component::Score{0, 0});
    }

    /**
     * Reload background layers based on accessibility settings
     */
    void BossMode::reloadBackgrounds()
    {
        for (auto& bg : backgroundLayers) {
            C.DestroyEntity(bg);
        }
        backgroundLayers.clear();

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
    void BossMode::loadAccessibilityConfig()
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
    void BossMode::onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event)
    {
        bool colorblindModeChanged = (event.colorblindModeIndex != cachedColorblindMode);
        cachedColorblindMode = event.colorblindModeIndex;
        cachedRemoveBackground = event.removeBackground;
        cachedFreezeBackground = event.freezeEnabled;

        if (colorblindModeChanged && sceneWasRendered) {
            reloadBackgrounds();
        }
    }

    void BossMode::addPlayer(int id, int x, int y)
    {
        engine::Entity player = C.CreateEntity();
        C.AddComponent(player, game::component::Transform2D{static_cast<float>(x), static_cast<float>(y), 0.f});
        C.AddComponent(player, game::component::Velocity{0.f, 0.f});
        C.AddComponent(player, game::component::PlayerTag{id});
        C.AddComponent(player, game::component::Health{3});

        const auto& playerSpriteView = constant::playerSprite::PLAYERS_SPRITES[id - 1];
        std::string playerSpriteCfg(playerSpriteView.data(), playerSpriteView.size());
        C.AddComponent(player, game::component::SpriteConfig{playerSpriteCfg});
        players[id] = player;
    }

    void BossMode::removePlayer(int id)
    {
        if (id < 0 || players.find(id) == players.end())
            return;
        engine::Entity player = players[id];
        C.DestroyEntity(player);
        players.erase(id);
    }

    void BossMode::addEnemy(int id, int type, int x, int y, float frequence, float amplification, float phase, int movementType)
    {
        if (id < 0 || !enemySpawnerSystem)
            return;
        enemySpawnerSystem->manuallyAddEnemy(ScenesEnum::BossMode, type, x, y, frequence, amplification, phase, movementType);
    }

    void BossMode::addPowerUp(int type, int x, int y)
    {
        PowerUpSystem::spawnPowerUp(&C, type, x, y);
    }

    void BossMode::addTriPointEnemy(int id, int type, int x, int y, int controlX, int controlY, int targetX, int targetY)
    {
        if (id < 0 || !enemySpawnerSystem)
            return;
        enemySpawnerSystem->manuallyAddTriPointEnemy(ScenesEnum::BossMode, type, x, y, controlX, controlY, targetX, targetY);
    }

    std::tuple<int, int> BossMode::getPlayerPosition(int id) const
    {
        if (id < 0 || players.find(id) == players.end())
            return std::make_tuple(-1, -1);
        engine::Entity player = players.at(id);
        if (!C.HasComponent<game::component::Transform2D>(player))
            return std::make_tuple(-1, -1);
        const auto& transform = C.GetComponent<game::component::Transform2D>(player);
        return std::make_tuple(static_cast<int>(transform.x), static_cast<int>(transform.y));
    }

    void BossMode::setPlayerPosition(int id, int x, int y)
    {
        if (id < 0)
            return;
        if (players.find(id) == players.end())
            addPlayer(id, x, y);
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

    void BossMode::initializeBossPhase()
    {
        if (bossPhaseInitialized || !bossSpawnerSystem)
            return;
        bossSpawnerSystem->startBossPhase();
        bossPhaseInitialized = true;
    }

    void BossMode::update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in)
    {
        bool escapeCurrentlyPressed = R.isKeyDown(renderer::Key::Escape) || R.isControllerButtonDown(renderer::ControllerButton::ButtonB);
        if (escapeCurrentlyPressed && !escapeWasPressed)
        {
            if (_switchScene)
                _switchScene(ScenesEnum::MENU);
        }
        escapeWasPressed = escapeCurrentlyPressed;

        initializeBossPhase();

        if (!players.empty())
        {
            #ifndef SERVER_MODE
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
            if (powerUpSystem)
                powerUpSystem->updateWithLog(dt);
            if (obstacleCollisionSystem)
                obstacleCollisionSystem->updateWithLog(dt);
            gameOverSystem->updateWithLog(dt);

            bulletSystem->updateWithLog(dt);
            healthSystem->updateWithLog(dt);

            if (bossSpawnerSystem)
                bossSpawnerSystem->updateWithLog(dt);

            if (aternosShootSystem)
                aternosShootSystem->updateWithLog(dt);


            if (!cachedRemoveBackground && !cachedFreezeBackground)
            {
                backgroundSystem->updateWithLog(dt);
            }
            anim->updateWithLog(dt);
            scoreSystem->updateWithLog(dt);
            scoreDisplay.update(&C);
        }

        cleanupSystem->updateWithLog(dt);
    }

    void BossMode::render()
    {
        sceneWasRendered = true;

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

#ifndef SERVER_MODE
        chargeBar.render(R);
#endif
        scoreDisplay.render(R);
        stageDisplay.render(R);
    }
} // namespace BossMode
