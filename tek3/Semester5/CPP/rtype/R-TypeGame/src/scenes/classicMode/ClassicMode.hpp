/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClassicMode
*/

#include "../ScenesEnum.hpp"
#include "game/core/RenderPass.hpp"
#include "game/scene/SceneECS.hpp"
#include "system/AnimationSystem.hpp"
#include "system/BackgroundSystem.hpp"
#include "system/BossSpawnerSystem.hpp"
#include "system/BulletSystem.hpp"
#include "system/CleanupSystem.hpp"
#include "system/ObstacleCollisionSystem.hpp"
#include "system/PowerUpSystem.hpp"
#include "system/EnemySpawnerSystem.hpp"
#include "system/GameOverSystem.hpp"
#include "system/HealthSystem.hpp"
#include "system/MovementSystem.hpp"
#include "system/PlayerInputSystem.hpp"
#include "system/ScoreSystem.hpp"
#include "system/ShootAternosSystem.hpp"
#include "system/ShootBlitzcrankSystem.hpp"
#include "system/SpriteConfigLoaderSystem.hpp"
#include "system/SpriteRenderSystem.hpp"
#include "system/TailoredMovementSystem.hpp"
#include "system/BossBulletSystem.hpp"
#include "widgets/ChargeBar.hpp"
#include "widgets/ScoreDisplay.hpp"
#include "widgets/StageDisplay.hpp"
#include "events/AccessibilityConfigChangedEvent.hpp"

#include <fstream>
#include <map>
#include <memory>
#include <string>
#include <vector>

#pragma once

namespace classicMode
{

    class ClassicMode : public game::scene::SceneECS
    {
      public:
        ClassicMode(engine::Coordinator& ref, renderer::IRenderer& renderer, int clientId, IScene::SwitchSceneFunction switchScene = nullptr);
        ~ClassicMode() = default;

        void update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in) override;

        void update(float dt, const game::core::InputState& in) override
        { } // --- IGNORE ---

        void render() override;
        void loadAssets() override;

        void startScene() override;

        void                 addPlayer(int id, int x, int y) override;
        void                 removePlayer(int id) override;
        void                 addEnemy(int id, int type, int x, int y, float frequence, float amplification, float phase, int movementType) override;
        void                 addTriPointEnemy(int id, int type, int x, int y, int controlX, int controlY, int targetX, int targetY) override;
        std::tuple<int, int> getPlayerPosition(int id) const override;
        void                 setPlayerPosition(int id, int x, int y) override;

        void addPowerUp(int type, int x, int y) override;

      private:
        std::vector<std::shared_ptr<engine::ISystem>> gameSystems;
        std::shared_ptr<PlayerInputSystem>            input;                 // Player input system
        std::shared_ptr<MovementSystem>               movement;              // Movement system
        std::shared_ptr<SpriteRenderSystem>           spriteView;            // Sprite rendering system (signature marker)
        std::shared_ptr<AnimationSystem>              anim;                  // Animation system
        std::shared_ptr<SpriteConfigLoaderSystem>     loader;                // Sprite config loader system
        std::shared_ptr<BackgroundSystem>             backgroundSystem;      // Background scrolling system
        std::shared_ptr<BulletSystem>                 bulletSystem;          // Bullet management system
        std::shared_ptr<EnemySpawnerSystem>           enemySpawnerSystem;    // Enemy spawner system
        std::shared_ptr<CleanupSystem>                cleanupSystem;         // Cleanup system to remove off-screen entities
        std::shared_ptr<TailoredMovementSystem>       tailoredMovement;      // Tailored movement system
        std::shared_ptr<HealthSystem>                 healthSystem;          // Health management system
        std::shared_ptr<ObstacleCollisionSystem>      obstacleCollisionSystem; // Player vs obstacle collision system
        std::shared_ptr<ShootBlitzcrankSystem>        blitzcrankShootSystem; // Enemy shooting system
        std::shared_ptr<ScoreSystem>                  scoreSystem;           // Global score system
        std::shared_ptr<BossSpawnerSystem>            bossSpawnerSystem;     // Boss system
        std::shared_ptr<GameOverSystem>               gameOverSystem;        // Game over system
        std::shared_ptr<ShootAternosSystem>           aternosShootSystem;    // Boss shoot
        std::shared_ptr<PowerUpSystem>                powerUpSystem;         // Power-up system
        std::shared_ptr<BossBulletSystem>             bossBulletSystem;      // Boss bullet system

        std::unordered_map<unsigned, engine::Entity> players{};

        std::vector<engine::Entity> player_bullets{};
        std::vector<engine::Entity> enemies_bullets{};

        std::vector<engine::Entity> backgroundLayers{};
        std::vector<engine::Entity> enemies{};

        // Settings key (only)
        bool escapeWasPressed = false;

        // UI components
        ui::ChargeBar    chargeBar;
        ui::ScoreDisplay scoreDisplay;
        ui::StageDisplay stageDisplay;

        // Game state
        ui::GamePhase currentGamePhase;
        int           bossPhaseScoreThreshold;

        // Methods for phase management
        void updateGamePhase(float dt);

        void getGameSystems();     // Get all game-specific systems
        void createGameEntities(); // Create all game-specific entities

        // Accessibility
        int lastColorblindMode = 0;
        bool sceneWasRendered = false;
        void reloadBackgrounds();

        // Accessibility config cache
        int cachedColorblindMode = 0;
        bool cachedRemoveBackground = false;
        bool cachedFreezeBackground = false;

        // Methods for accessibility config management
        void loadAccessibilityConfig();
        void onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event);

        // Keybindings access for gameplay
        struct KeyBinding
        {
            renderer::Key key;
            std::string   displayName;
        };

        std::map<std::string, KeyBinding> keyBindings = {
            {"Move Up", {renderer::Key::Up, "UP"}},
            {"Move Down", {renderer::Key::Down, "DOWN"}},
            {"Move Left", {renderer::Key::Left, "LEFT"}},
            {"Move Right", {renderer::Key::Right, "RIGHT"}},
            {"Shoot", {renderer::Key::Space, "SPACE"}},
        };
        void          loadKeyBindings();
        renderer::Key getKeyForAction(const std::string& actionName);
    };
} // namespace ClassicMode
