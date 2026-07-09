/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ScoreSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"
#include "engine/eventBus/EventBusManager.hpp"
#include "engine/event/ScoreUpdateEvent.hpp"

#include <iostream>
#include <vector>

/**
 * Score system: handles score gain from enemy kills and score loss over time
 */
struct ScoreSystem : public engine::ASystem<ScoreSystem>
{
    engine::Coordinator* C; // Reference to the coordinator

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit ScoreSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    /**
     * Update implementation: handles score loss over time
     * @param dt Delta time since last update
     */
    void updateImpl(float dt)
    {
        // Handle score loss over time
        for (auto entity : mEntities)
        {
            auto& score = C->GetComponent<game::component::Score>(entity);

            // Update timer for score loss
            score.timeSinceLastLoss += dt;

            // Lose score every second if scorePerSecondLoss > 0
            if (score.timeSinceLastLoss >= 1.0f && score.scorePerSecondLoss > 0)
            {
                score.loseScore(score.scorePerSecondLoss);
                score.timeSinceLastLoss = 0.0f;

                std::cout << "Score lost: " << score.scorePerSecondLoss
                          << " points. Current score: " << score.currentScore << std::endl;
            }
        }
    }

    // Static method to add score when enemy is killed
    static void addScoreForEnemyKill(engine::Coordinator* coordinator, engine::Entity enemy)
    {
        // Update the score when an enemy is killed on the server side
        #ifdef SERVER_MODE
            int pointsToAdd = 100; // Default value
            if (coordinator->HasComponent<game::component::ScoreValue>(enemy))
            {
                auto& scoreValue = coordinator->GetComponent<game::component::ScoreValue>(enemy);
                pointsToAdd      = scoreValue.points;
            }

            // Find the global score entity and add points
            auto scoreEntities = coordinator->GetEntitiesWithComponent<game::component::Score>();
            for (auto scoreEntity : scoreEntities)
            {
                auto& score = coordinator->GetComponent<game::component::Score>(scoreEntity);
                score.addScore(pointsToAdd);

                std::cout << "Enemy killed! +" << pointsToAdd
                        << " points. Total score: " << score.currentScore << std::endl;
            }
            // Notify clients about score update
            engine::eventBus::EventBusPtr serverEventBus = engine::eventBus::EventBusManager::getBus(engine::eventBus::SERVER_EVENT_BUS);
            serverEventBus->publish<engine::event::ScoreUpdateEvent>(engine::event::ScoreUpdateEvent{
                getCurrentScore(coordinator)
            });
        #endif
    }

    // Get current global score
    static int getCurrentScore(engine::Coordinator* coordinator)
    {
        auto scoreEntities = coordinator->GetEntitiesWithComponent<game::component::Score>();
        if (!scoreEntities.empty())
        {
            auto& score = coordinator->GetComponent<game::component::Score>(scoreEntities[0]);
            return score.currentScore;
        }
        return 0;
    }

    // Set score loss per second (useful for difficulty scaling)
    static void setScoreLossPerSecond(engine::Coordinator* coordinator, int lossPerSecond)
    {
        auto scoreEntities = coordinator->GetEntitiesWithComponent<game::component::Score>();
        for (auto scoreEntity : scoreEntities)
        {
            auto& score              = coordinator->GetComponent<game::component::Score>(scoreEntity);
            score.scorePerSecondLoss = lossPerSecond;

            std::cout << "Score loss per second set to: " << lossPerSecond << std::endl;
        }
    }
};