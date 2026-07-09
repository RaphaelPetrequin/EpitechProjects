/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IGame
*/

#include "engine/eventBus/EventBus.hpp"
#include "game/core/InputState.hpp"
#include "renderer/IRenderer.hpp"

#include <tuple>
#include <unordered_map>

#pragma once

namespace game::core
{

    /**
     * IGame interface: defines the basic game structure
     * update(dt, in)   update the game state with delta time and input state
     * render()         render the game state
     */
    class IGame
    {
      public:
        IGame()          = default;
        virtual ~IGame() = default;

        virtual bool hasGameStarted()             = 0;
        virtual void setGameStarted(bool started) = 0;

        virtual void startGameStage(int scenedId) = 0;

        virtual void                 setId(int id)                                                                                                 = 0;
        virtual void                 addPlayer(int id, int x = 100, int y = 300)                                                                   = 0;
        virtual void                 removePlayer(int id)                                                                                          = 0;
        virtual std::tuple<int, int> getPlayerPosition(int id) const                                                                               = 0;
        virtual void                 setPlayerPosition(int id, int x, int y)                                                                       = 0;
        virtual void                 addEnemy(int id, int type, int x, int y, float frequence, float amplification, float phase, int movementType) = 0;
        virtual void                 addTriPointEnemy(int id, int type, int x, int y, int controlX, int controlY, int targetX, int targetY)        = 0;
        virtual void                 setSceneScore(int score)                                                                                      = 0;
        virtual int                  getSceneScore() const                                                                                         = 0;
        virtual void                 addPowerUp(int type, int x, int y)                                                                            = 0;

        virtual void update(float dt, const InputState& in) = 0;

        virtual void update(float dt, const std::unordered_map<unsigned, InputState>& in)
        {
            (void) dt;
            (void) in;
        } // --- IGNORE ---

        virtual void render()                  = 0;
        virtual bool isCurrentECSScene() const = 0;
        virtual int  getCurrentSceneId() const = 0;

        virtual void addKnownBus(const std::string& name, std::shared_ptr<engine::eventBus::EventBus> bus) = 0;
    };

} // namespace game::core