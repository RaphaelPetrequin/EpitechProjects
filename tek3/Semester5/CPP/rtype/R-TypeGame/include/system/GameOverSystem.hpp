/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameOverSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"
#include "renderer/IRenderer.hpp"

#include <iostream>

/**
 * GameOverSystem: monitors the player health and closes the game after too many hits
 */
struct GameOverSystem : public engine::ASystem<GameOverSystem>
{
    engine::Coordinator* C;
    renderer::IRenderer* renderer;
    int                  maxHits;
    bool                 gameOverTriggered{false};

    explicit GameOverSystem(engine::Coordinator& ref, renderer::IRenderer& rendererRef, int allowedHits = 3)
        : C(&ref)
        , renderer(&rendererRef)
        , maxHits(allowedHits)
    {
    }

    void resetGameOver()
    {
        gameOverTriggered = false;
    }

    void updateImpl(float)
    {
        if (gameOverTriggered)
            return;

        for (auto entity : mEntities)
        {
            auto* health = C->TryGetComponent<game::component::Health>(entity);
            if (!health)
                continue;

            if (health->currentHealth <= 0)
            {
                gameOverTriggered = true;
                int totalLives    = health->maxHealth > 0 ? health->maxHealth : maxHits;
                maxHits           = totalLives;
                std::cout << "Player defeated after " << totalLives << " hits. Closing game." << std::endl;
                // renderer->requestClose();
                // break;
            }
        }
    }
};
