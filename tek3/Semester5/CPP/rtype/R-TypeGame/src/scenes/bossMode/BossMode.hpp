/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BossMode
*/

#pragma once

#include "../ScenesEnum.hpp"
#include "game/core/RenderPass.hpp"
#include "game/scene/SceneECS.hpp"
#include "system/AnimationSystem.hpp"
#include "system/BackgroundSystem.hpp"
#include "system/BossSpawnerSystem.hpp"
#include "system/BulletSystem.hpp"
#include "system/CleanupSystem.hpp"
#include "system/GameOverSystem.hpp"
#include "system/HealthSystem.hpp"
#include "system/MovementSystem.hpp"
#include "system/EnemySpawnerSystem.hpp"
#include "system/ObstacleCollisionSystem.hpp"
#include "system/PowerUpSystem.hpp"
#include "system/PlayerInputSystem.hpp"
#include "system/ScoreSystem.hpp"
#include "system/ShootAternosSystem.hpp"
#include "system/SpriteConfigLoaderSystem.hpp"
#include "system/SpriteRenderSystem.hpp"
#include "system/TailoredMovementSystem.hpp"
#include "widgets/ChargeBar.hpp"
#include "widgets/ScoreDisplay.hpp"
#include "widgets/StageDisplay.hpp"
#include "events/AccessibilityConfigChangedEvent.hpp"

#include <memory>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace bossMode
{
    class BossMode : public game::scene::SceneECS
    {
      public:
        BossMode(engine::Coordinator& ref, renderer::IRenderer& renderer, unsigned clientId, IScene::SwitchSceneFunction switchScene = nullptr);
        ~BossMode() = default;

        void update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in) override;
        void update(float, const game::core::InputState&) override { } // --- IGNORE ---
        void render() override;
        void loadAssets() override;

        void startScene() override;

        void                 addPlayer(int id, int x, int y) override;
        void                 removePlayer(int id) override;
        void                 addEnemy(int id, int type, int x, int y, float frequence, float amplification, float phase, int movementType) override;
        void                 addTriPointEnemy(int id, int type, int x, int y, int controlX, int controlY, int targetX, int targetY) override;
        std::tuple<int, int> getPlayerPosition(int id) const override;
        void                 setPlayerPosition(int id, int x, int y) override;
        void                 addPowerUp(int type, int x, int y) override;

      private:
        std::shared_ptr<PlayerInputSystem>       input;
        std::shared_ptr<MovementSystem>          movement;
        std::shared_ptr<TailoredMovementSystem>  tailoredMovement;
        std::shared_ptr<SpriteRenderSystem>      spriteView;
        std::shared_ptr<AnimationSystem>         anim;
        std::shared_ptr<SpriteConfigLoaderSystem> loader;
        std::shared_ptr<BackgroundSystem>        backgroundSystem;
        std::shared_ptr<BulletSystem>            bulletSystem;
        std::shared_ptr<CleanupSystem>           cleanupSystem;
        std::shared_ptr<HealthSystem>            healthSystem;
        std::shared_ptr<ObstacleCollisionSystem> obstacleCollisionSystem;
        std::shared_ptr<ScoreSystem>             scoreSystem;
        std::shared_ptr<BossSpawnerSystem>       bossSpawnerSystem;
        std::shared_ptr<GameOverSystem>          gameOverSystem;
        std::shared_ptr<ShootAternosSystem>      aternosShootSystem;
        std::shared_ptr<EnemySpawnerSystem>      enemySpawnerSystem;
        std::shared_ptr<PowerUpSystem>           powerUpSystem;

        std::unordered_map<unsigned, engine::Entity> players;
        std::vector<engine::Entity>                  backgroundLayers;

        bool escapeWasPressed     = false;
        bool bossPhaseInitialized = false;

        ui::ChargeBar    chargeBar;
        ui::ScoreDisplay scoreDisplay;
        ui::StageDisplay stageDisplay;

        void createGameEntities();
        void getGameSystems();
        void initializeBossPhase();

        int cachedColorblindMode = 0;
        bool cachedRemoveBackground = false;
        bool cachedFreezeBackground = false;
        int lastColorblindMode = 0;
        bool sceneWasRendered = false;

        void loadAccessibilityConfig();
        void onAccessibilityConfigChanged(const game::events::AccessibilityConfigChangedEvent& event);
        void reloadBackgrounds();
    };
} // namespace BossMode
