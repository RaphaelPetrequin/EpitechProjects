/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AGame
*/

#pragma once

#include "IGame.hpp"
#include "engine/eventBus/EventBus.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "game/scene/IScene.hpp"
#include "game/scene/SceneECS.hpp"

namespace game::core
{
    class AGame : public IGame
    {
      public:
        AGame(engine::Coordinator&                                                         ref,
              renderer::IRenderer&                                                         renderer,
              std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>> knownBuses)
            : C(ref), R(renderer)
        {
            engine::eventBus::EventBusManager::addKnownBuses(knownBuses);
        }

        virtual ~AGame() = default;

        virtual bool hasGameStarted()
        {
            return _hasGameStarted;
        }

        virtual void setGameStarted(bool started)
        {
            _hasGameStarted = started;
        }

        virtual void SwitchToFirstECSScene(int sceneId) = 0;

        virtual void startGameStage(int sceneId) override
        {
            SwitchToFirstECSScene(sceneId);
        }

        void addKnownBus(const std::string& name, std::shared_ptr<engine::eventBus::EventBus> bus) override
        {
            if (bus)
                engine::eventBus::EventBusManager::addKnownBuses({{name, bus}});
        }

        /**
         * Set the unique ID for this client and add the player entity
         * @param id Unique identifier
         */
        virtual void setId(int clientId) override
        {
            _id = clientId;
            addPlayer(_id);
        }

        /**
         * Add a player entity to all ECS scenes
         * @param id Player entity ID
         * @param x Initial X position
         * @param y Initial Y position
         */
        virtual void addPlayer(int id, int x = 100, int y = 300) override
        {
            for (auto& scene : scenes)
            {
                if (scene->isEcsScene())
                {
                    std::static_pointer_cast<game::scene::SceneECS>(scene)->addPlayer(id, x, y);
                }
            }
            playersIds.push_back(id);
        }

        /**
         * Get the position of a player entity
         * @param id Player entity ID
         * @return A tuple containing the X and Y position of the player
         */
        virtual std::tuple<int, int> getPlayerPosition(int id) const override
        {
            if (currentScene->isEcsScene())
            {
                return std::static_pointer_cast<game::scene::SceneECS>(currentScene)->getPlayerPosition(id);
            }
            return std::make_tuple(-1, -1); // Return invalid position if scene is
        }

        /**
         * Change the position of a player entity
         * @param id Player entity ID
         * @param x New X position
         * @param y New Y position
         */
        virtual void setPlayerPosition(int id, int x, int y) override
        {
            if (currentScene->isEcsScene())
            {
                std::static_pointer_cast<game::scene::SceneECS>(currentScene)->setPlayerPosition(id, x, y);
            }
        }

        /**
         * Remove a player entity from all ECS scenes
         * @param id Player entity ID
         */
        virtual void removePlayer(int id) override
        {
            for (auto& scene : scenes)
            {
                if (scene->isEcsScene())
                {
                    std::static_pointer_cast<game::scene::SceneECS>(scene)->removePlayer(id);
                }
            }
            playersIds.erase(std::remove(playersIds.begin(), playersIds.end(), id), playersIds.end());
        }

        virtual void addEnemy(int id, int type, int x, int y, float frequence, float amplification, float phase, int movementType) override
        {
            if (currentScene->isEcsScene())
            {
                std::static_pointer_cast<game::scene::SceneECS>(currentScene)->addEnemy(id, type, x, y, frequence, amplification, phase, movementType);
            }
        }

        virtual void addTriPointEnemy(int id, int type, int x, int y, int controlX, int controlY, int targetX, int targetY) override
        {
            if (currentScene->isEcsScene())
            {
                std::static_pointer_cast<game::scene::SceneECS>(currentScene)->addTriPointEnemy(id, type, x, y, controlX, controlY, targetX, targetY);
            }
        }

        virtual void setSceneScore(int score) override
        {
            if (currentScene->isEcsScene())
            {
                std::static_pointer_cast<game::scene::SceneECS>(currentScene)->setSceneScore(score);
            }
        }

        virtual int getSceneScore() const override
        {
            if (currentScene->isEcsScene())
            {
                auto scoreEntities = C.GetEntitiesWithComponent<game::component::Score>();
                if (!scoreEntities.empty())
                {
                    auto& score = C.GetComponent<game::component::Score>(scoreEntities[0]);
                    return score.currentScore;
                }
            }
            return 0;
        }

        virtual void addPowerUp(int type, int x, int y) override
        {
            if (currentScene->isEcsScene())
            {
                std::static_pointer_cast<game::scene::SceneECS>(currentScene)->addPowerUp(type, x, y);
            }
        }

        virtual void update(float dt, const InputState& in) override = 0;

        virtual void update(float dt, const std::unordered_map<unsigned, InputState>& in) override
        {
            (void) dt;
            (void) in;
        } // --- IGNORE ---

        virtual void render() override = 0;

        bool isCurrentECSScene() const
        {
            return currentScene && currentScene->isEcsScene();
        }

        int getCurrentSceneId() const override
        {
            return _currentSceneID;
        }

      protected:
        std::vector<std::shared_ptr<scene::IScene>> scenes{};            // List of scenes
        std::shared_ptr<scene::IScene>              currentScene{};      // Current scene
        int                                         _currentSceneID{-1}; // Current scene ID
        engine::Coordinator&                        C;
        renderer::IRenderer&                        R;
        std::vector<int>                            playersIds{}; // List of player entity IDs
        int                                         _id{-1};
        bool                                        _hasGameStarted{false};

        /**
         * Switch to a different scene
         * @param scene Shared pointer to the new scene
         */
        virtual void switchScene(int sceneID) = 0;
    };
} // namespace game::core