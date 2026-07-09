/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SceneECS
*/

#pragma once

#include "AScene.hpp"
#include "engine/logger/Logger.hpp"

namespace game::scene
{
    /**
     * SceneECS class: base class for ECS-based scenes
     * Inherits from AScene and adds coordinator and render pass
     */
    class SceneECS : public AScene
    {
      private:
        int _sceneID;

      protected:
        engine::Coordinator& C;
        renderer::IRenderer& R;
        core::RenderPass2D   renderPass;
        unsigned             _clientId;

      public:
        SceneECS(engine::Coordinator& ref, renderer::IRenderer& renderer, unsigned clientId, SwitchSceneFunction switchScene = nullptr)
            : AScene(switchScene), C(ref), R(renderer), renderPass(C), _clientId(clientId)
        { }

        ~SceneECS() = default;

        void update(float dt, const std::unordered_map<unsigned, core::InputState>& in) override = 0;
        void render() override                                                                   = 0;

        virtual void                 addPlayer(int id, int x, int y)                                                                               = 0;
        virtual void                 removePlayer(int id)                                                                                          = 0;
        virtual void                 addEnemy(int id, int type, int x, int y, float frequence, float amplification, float phase, int movementType) = 0;
        virtual void                 addTriPointEnemy(int id, int type, int x, int y, int controlX, int controlY, int targetX, int targetY)        = 0;
        virtual std::tuple<int, int> getPlayerPosition(int id) const                                                                               = 0;
        virtual void                 setPlayerPosition(int id, int x, int y)                                                                       = 0;
        virtual void                 setSceneScore(int scoreValue) {
          auto scoreEntities = C.GetEntitiesWithComponent<game::component::Score>();
          if (!scoreEntities.empty())
          {
              auto& score  = C.GetComponent<game::component::Score>(scoreEntities[0]);
              score.setScore(scoreValue);
          }
        }

        virtual void addPowerUp(int type, int x, int y) {
            // Default implementation does nothing
        }

        virtual void loadAssets() = 0;

        virtual void startScene() = 0;

        virtual void cleanEntities() {
            LOG_INFO_TO_FILE("Cleaning all entities from the scene.");
            C.removeAllEntities();
        }

        void setClientId(unsigned clientId)
        {
            _clientId = clientId;
        }

        bool isGuiScene() const override
        {
            return false;
        }

        bool isEcsScene() const override
        {
            return true;
        }
    };

} // namespace game::scene