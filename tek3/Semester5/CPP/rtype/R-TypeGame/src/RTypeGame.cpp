/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Game.cpp
*/

#include "RTypeGame.hpp"

#include "config/ConfigLoader.hpp"
#include "engine/Coordinator.hpp"
#include "engine/logger/Logger.hpp"
#include "game/component/IComponents.hpp"
#include "game/core/InputState.hpp"
#include "game/core/RenderPass.hpp"
#include "onEventTrigger/registerServerTrigger.hpp"
#include "scenes/ScenesEnum.hpp"

#include "config/ConfigLoader.hpp"
#include "config/RuntimeConfig.hpp"
#include "system/ObstacleCollisionSystem.hpp"
#include "system/PowerUpSystem.hpp"

#define RAYLIB_NO_WINDOWS_H
#include "raylib.h"

// File-scope music state for background music
#ifndef SERVER_MODE
static Music g_backgroundMusic = {0};
static bool  g_musicLoaded     = false;
#endif

#include <functional>
#include <iostream>
#include <memory>

/**
 * Game constructor: register components, systems, signatures, create entities
 * @param ref Reference to the engine coordinator
 * @param renderer Reference to the renderer
 */
RTypeGame::RTypeGame(engine::Coordinator& ref, renderer::IRenderer& renderer,
                     std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>> knownBuses)
    : AGame(ref, renderer, knownBuses)
{
#ifdef SERVER_MODE
    LOG_INFO_TO_FILE("Starting game in SERVER mode");
#else
    LOG_INFO_TO_FILE("Starting game in CLIENT mode");
#endif

    registerGameComponents();
    registerGameSystems();
    setGameSignatures();

#ifdef SERVER_MODE
    LOG_INFO_TO_FILE("Registering server event triggers");
    // Register event triggers
    onEventTrigger::registerServerTrigger(ref);
#endif

    auto switchScene    = [this](int id) { this->switchScene(id); };
    auto getGameStarted = [this]() { return this->hasGameStarted(); };
    
    auto menuScene = std::make_shared<menu::Menu>(renderer, switchScene, getGameStarted);
    menuScene->startScene();
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(menuScene));
    
    auto settingsScene = std::make_shared<settings::Settings>(renderer, switchScene);
    settingsScene->startScene();
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(settingsScene));
    
    auto controlsScene = std::make_shared<controls::Controls>(renderer, switchScene);
    controlsScene->startScene();
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(controlsScene));
    
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(std::make_shared<accessibility::Accessibility>(renderer, switchScene)));
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(std::make_shared<loading::Loading>(renderer, switchScene)));
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(std::make_shared<roomselection::RoomSelection>(renderer, switchScene)));
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(std::make_shared<classicMode::ClassicMode>(ref, renderer, _id, switchScene)));
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(std::make_shared<endlessMode::EndlessMode>(ref, renderer, _id, switchScene)));
    scenes.push_back(std::static_pointer_cast<game::scene::IScene>(std::make_shared<bossMode::BossMode>(ref, renderer, _id, switchScene)));
#ifdef SERVER_MODE
    switchScene(ScenesEnum::ClassicMode);
#else
    switchScene(ScenesEnum::MENU);
#endif

#ifndef SERVER_MODE
    // Load and start background music once
    if (IsAudioDeviceReady() && !g_musicLoaded)
    {
        g_backgroundMusic = LoadMusicStream("assets/music/space-asteroids.mp3");
        g_musicLoaded     = (g_backgroundMusic.stream.buffer != nullptr);
        if (g_musicLoaded)
        {
            PlayMusicStream(g_backgroundMusic);
        }
    }
#endif
}

/**
 * Update the game state
 * @param dt Delta time since last update
 * @param in Current input state
 */
void RTypeGame::update(float dt, const game::core::InputState& in)
{
#ifndef SERVER_MODE
    // Update music stream and volume from config
    if (IsAudioDeviceReady() && g_musicLoaded)
    {
        UpdateMusicStream(g_backgroundMusic);
        game::config::ConfigLoader cfg("config/game.cfg");
        cfg.load();
        game::config::ConfigLoader accessCfg("config/accessibility.cfg");
        accessCfg.load();
        float musicVol = cfg.getFloat("musicVolume", 50.0f) / 100.0f;
        bool sr = cfg.getBool("screenReaderEnabled", false) || accessCfg.getBool("screenReaderEnabled", false);
        if (sr) musicVol *= 0.20f;
        SetMusicVolume(g_backgroundMusic, musicVol);
    }
#endif
    currentScene->update(dt, in);
}

/**
 * Update the game state with multiple players input
 * @param dt Delta time since last update
 * @param in Array of input states for multiple players
 */
void RTypeGame::update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in)
{
#ifndef SERVER_MODE
    // Update music stream and volume from config (multi-input path)
    if (IsAudioDeviceReady() && g_musicLoaded)
    {
        UpdateMusicStream(g_backgroundMusic);
        game::config::ConfigLoader cfg("config/game.cfg");
        cfg.load();
        game::config::ConfigLoader accessCfg("config/accessibility.cfg");
        accessCfg.load();
        float musicVol = cfg.getFloat("musicVolume", 50.0f) / 100.0f;
        bool sr = cfg.getBool("screenReaderEnabled", false) || accessCfg.getBool("screenReaderEnabled", false);
        if (sr) musicVol *= 0.20f;
        SetMusicVolume(g_backgroundMusic, musicVol);
    }
#endif
    if (!currentScene->isEcsScene())
    {
        // If current scene is not an ECS scene, ignore multi-input update
        return;
    }
    // Call the ECS scene's multi-input update
    static_cast<game::scene::SceneECS&>(*currentScene).update(dt, in);
}

/**
 * Render the game state
 * @param R Reference to the renderer
 */
void RTypeGame::render()
{
    currentScene->render();
}

/**
 * Switch to a different scene
 * @param sceneID ID of the new scene
 */
void RTypeGame::switchScene(int sceneID)
{
    if (sceneID < 0 || sceneID >= static_cast<int>(scenes.size()))
    {
        std::cerr << "Invalid scene ID: " << sceneID << std::endl;
        return;
    }
    _currentSceneID = sceneID;
    LOG_INFO_TO_FILE("Switching to scene ID: " + std::to_string(sceneID));
    LOG_INFO_TO_PERF_FILE("[SWITCH]:" + std::to_string(sceneID));

    currentScene = scenes[sceneID];
    if (currentScene->isEcsScene())
    {
        if (!hasGameStarted())
        {
            setGameStarted(true);
        }
        std::static_pointer_cast<game::scene::SceneECS>(currentScene)->cleanEntities();
        std::static_pointer_cast<game::scene::SceneECS>(currentScene)->startScene();
        std::static_pointer_cast<game::scene::SceneECS>(currentScene)->loadAssets();
    }
}

void RTypeGame::SwitchToFirstECSScene(int sceneId)
{
    int ecsCount = 0;

    for (size_t i = 0; i < scenes.size(); ++i)
    {
        if (scenes[i]->isEcsScene() && ecsCount == sceneId)
        {
            LOG_INFO_TO_FILE("Switching to ECS scene index: " + std::to_string(ecsCount));
            switchScene(static_cast<int>(i));
            return;
        }
        if (scenes[i]->isEcsScene())
        {
            LOG_DEBUG_TO_FILE("Skipping ECS scene index: " + std::to_string(ecsCount));
            ecsCount++;
        }
    }
    LOG_ERROR_TO_FILE("No ECS scene found to switch to.");
}

/**
 * Register all game-specific components
 */
void RTypeGame::registerGameComponents()
{
    // Register all the object properties as components
    C.RegisterComponent<game::component::Transform2D>();
    C.RegisterComponent<game::component::Velocity>();
    C.RegisterComponent<game::component::TailoredMovement>();
    C.RegisterComponent<game::component::Health>();

    // Tags for enemy identification
    C.RegisterComponent<game::component::EnemyTag>();
    C.RegisterComponent<game::component::EnemyT6JediTag>();
    C.RegisterComponent<game::component::EnemyBlitzcrankTag>();
    C.RegisterComponent<game::component::EnemySpinningTag>();
    C.RegisterComponent<game::component::BossTag>();
    C.RegisterComponent<game::component::AternosTag>();

    // Tags for Player
    C.RegisterComponent<game::component::PlayerTag>();

    // Tags for obstacles
    C.RegisterComponent<game::component::ObstacleTag>();

    // Tags for bullets and explosions
    C.RegisterComponent<game::component::BulletTag>();
    C.RegisterComponent<game::component::PlayerBulletTag>();
    C.RegisterComponent<game::component::EnemyBulletTag>();
    C.RegisterComponent<game::component::ExplosionTag>();

    // Sprite and rendering related components
    C.RegisterComponent<game::component::Sprite>();
    C.RegisterComponent<game::component::BackgroundTag>();
    C.RegisterComponent<game::component::SpriteSheet>();
    C.RegisterComponent<game::component::SpriteConfig>();
    C.RegisterComponent<game::component::SpriteLayer>();

    // Scoring components
    C.RegisterComponent<game::component::Score>();
    C.RegisterComponent<game::component::ScoreValue>();
    C.RegisterComponent<game::component::PowerUp>();
}

/**
 * Register all game-specific systems
 */
void RTypeGame::registerGameSystems()
{
    // Input system
    C.RegisterSystem<PlayerInputSystem>(C);

    // Movement systems
    C.RegisterSystem<MovementSystem>(C);
    C.RegisterSystem<TailoredMovementSystem>(C);
    C.RegisterSystem<ObstacleCollisionSystem>(C);

    // Rendering systems
    C.RegisterSystem<SpriteRenderSystem>();
    C.RegisterSystem<AnimationSystem>(C);
    C.RegisterSystem<SpriteConfigLoaderSystem>(C, R);
    C.RegisterSystem<BackgroundSystem>(C);

    // Enemy systems
    C.RegisterSystem<ShootBlitzcrankSystem>(C);
    C.RegisterSystem<EnemySpawnerSystem>(C, game::config::RuntimeConfig::getEnemySpawnIntervalSeconds());

    // Boss systems
    C.RegisterSystem<BossSpawnerSystem>(C);
    C.RegisterSystem<ShootAternosSystem>(C);
    C.RegisterSystem<BossBulletSystem>(C);

    // Combat systems
    C.RegisterSystem<BulletSystem>(C);
    C.RegisterSystem<HealthSystem>(C);

    // Scoring system
    C.RegisterSystem<ScoreSystem>(C);
    C.RegisterSystem<PowerUpSystem>(C);
    C.RegisterSystem<GameOverSystem>(C, R, game::config::RuntimeConfig::getPlayerLives());

    // Utility systems
    C.RegisterSystem<CleanupSystem>(C);
}

/**
 * Set signatures for all game-specific systems
 */
void RTypeGame::setGameSignatures()
{
    engine::Signature sig;

    sig.reset();
    sig.set(C.GetComponentType<game::component::Transform2D>(), true);
    sig.set(C.GetComponentType<game::component::Velocity>(), true);
    C.SetSystemSignature<MovementSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::Transform2D>(), true);
    sig.set(C.GetComponentType<game::component::PlayerTag>(), true);
    sig.set(C.GetComponentType<game::component::SpriteSheet>(), true);
    C.SetSystemSignature<ObstacleCollisionSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::Transform2D>(), true);
    C.SetSystemSignature<SpriteRenderSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::SpriteSheet>(), true);
    C.SetSystemSignature<AnimationSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::SpriteConfig>(), true);
    C.SetSystemSignature<SpriteConfigLoaderSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::PlayerTag>(), true);
    C.SetSystemSignature<PlayerInputSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::BackgroundTag>(), true);
    C.SetSystemSignature<BackgroundSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::BulletTag>(), true);
    C.SetSystemSignature<BulletSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::EnemySpinningTag>(), true);
    C.SetSystemSignature<BossBulletSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::Transform2D>(), true);
    sig.set(C.GetComponentType<game::component::ObstacleTag>(), false);
    C.SetSystemSignature<CleanupSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::Transform2D>(), true);
    sig.set(C.GetComponentType<game::component::TailoredMovement>(), true);
    C.SetSystemSignature<TailoredMovementSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::Health>(), true);
    C.SetSystemSignature<HealthSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::PlayerTag>(), true);
    sig.set(C.GetComponentType<game::component::Health>(), true);
    C.SetSystemSignature<GameOverSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::EnemyBlitzcrankTag>(), true);
    C.SetSystemSignature<ShootBlitzcrankSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::Score>(), true);
    C.SetSystemSignature<ScoreSystem>(sig);

    sig.reset();
    C.SetSystemSignature<BossSpawnerSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::AternosTag>(), true);
    sig.set(C.GetComponentType<game::component::SpriteSheet>(), true);
    sig.set(C.GetComponentType<game::component::Transform2D>(), true);
    C.SetSystemSignature<ShootAternosSystem>(sig);

    sig.reset();
    sig.set(C.GetComponentType<game::component::Transform2D>(), true);
    sig.set(C.GetComponentType<game::component::PowerUp>(), true);
    sig.set(C.GetComponentType<game::component::SpriteSheet>(), true);
    C.SetSystemSignature<PowerUpSystem>(sig);
}
