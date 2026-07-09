/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CleanupSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"

#include <iostream>
#include <unordered_set>
#include <vector>

/**
 * Optimized cleanup system: destroys entities that are too far off-screen
 * Uses spatial partitioning and frame-skipping for better performance
 */
struct CleanupSystem : public engine::ASystem<CleanupSystem>
{
    engine::Coordinator* C;

    // Screen boundaries with buffer zones
    static constexpr float SCREEN_WIDTH   = 1920.f;
    static constexpr float SCREEN_HEIGHT  = 1080.f;
    static constexpr float CLEANUP_MARGIN = 100.f;

    static constexpr float LEFT_BOUNDARY   = -CLEANUP_MARGIN;
    static constexpr float RIGHT_BOUNDARY  = SCREEN_WIDTH + CLEANUP_MARGIN;
    static constexpr float TOP_BOUNDARY    = -CLEANUP_MARGIN;
    static constexpr float BOTTOM_BOUNDARY = SCREEN_HEIGHT + CLEANUP_MARGIN;

    // Optimization variables
    int                  frameCounter      = 0;
    static constexpr int CLEANUP_FREQUENCY = 1; // Perform cleanup every N frames

    explicit CleanupSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    /**
     * Update routine that periodically removes entities that fall outside the gameplay bounds.
     * @param dt Delta time since the previous update (unused but kept for interface compatibility)
     */
    void updateImpl(float /*dt*/)
    {
        frameCounter++;

        // Skip cleanup on most frames for better performance
        if (frameCounter % CLEANUP_FREQUENCY != 0)
        {
            return;
        }

        std::vector<engine::Entity> toDestroy;
        toDestroy.reserve(32); // Pre-allocate expected size

        // Process entities with direct component checking (safer)
        processEntitiesBatch(toDestroy);

        // Destroy all out-of-bounds entities
        if (!toDestroy.empty())
        {
            for (auto entity : toDestroy)
            {
                C->DestroyEntity(entity);
            }

#ifdef DEBUG_CLEANUP
            std::cout << "Cleanup: Destroyed " << toDestroy.size() << " entities" << std::endl;
#endif
        }
    }

  private:
    /**
     * Check if entity is protected (should not be cleaned up)
     */
    bool isProtectedEntity(engine::Entity entity) const
    {
        // Directly verify critical components
        return C->HasComponent<game::component::PlayerTag>(entity) || C->HasComponent<game::component::ObstacleTag>(entity) || C->HasComponent<game::component::BossTag>(entity) || C->HasComponent<game::component::BackgroundTag>(entity);
    }

    /**
     * Process entities for cleanup in optimized batches
     */
    void processEntitiesBatch(std::vector<engine::Entity>& toDestroy)
    {
        for (auto entity : mEntities)
        {
            if (isProtectedEntity(entity))
            {
                continue;
            }

            auto& transform = C->GetComponent<game::component::Transform2D>(entity);

            // Use type-specific bounds checking
            if (isOutOfBoundsForEntityType(transform, entity))
            {
                toDestroy.push_back(entity);
            }
        }
    }

    /**
     * Enhanced bounds checking for different entity types
     */
    bool isOutOfBoundsForEntityType(const game::component::Transform2D& transform, engine::Entity entity) const
    {
        // Enemies get more margin
        if (C->HasComponent<game::component::EnemyTag>(entity))
        {
            return transform.x < -200.f || transform.x > SCREEN_WIDTH + 200.f || transform.y < -200.f || transform.y > SCREEN_HEIGHT + 200.f;
        }

        // Default bounds for other entities (power-ups, etc.)
        return transform.x < LEFT_BOUNDARY || transform.x > RIGHT_BOUNDARY || transform.y < TOP_BOUNDARY || transform.y > BOTTOM_BOUNDARY;
    }
};
