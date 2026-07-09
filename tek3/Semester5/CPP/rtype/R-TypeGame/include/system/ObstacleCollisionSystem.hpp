/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ObstacleCollisionSystem
*/

#pragma once

#include "SpatialGrid.hpp"
#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"

#include <algorithm>
#include <cmath>
#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

/**
 * Obstacle collision system: prevents players from passing through obstacles.
 */
struct ObstacleCollisionSystem : public engine::ASystem<ObstacleCollisionSystem>
{
    engine::Coordinator* C;
    engine::SpatialGrid  spatialGrid;

    explicit ObstacleCollisionSystem(engine::Coordinator& ref)
        : C(&ref)
    {
    }

    void updateImpl(float /*dt*/)
    {
        cleanupOrphanedPlayers();
        buildSpatialGrid();

        for (auto player : mEntities)
        {
            auto* transform   = C->TryGetComponent<game::component::Transform2D>(player);
            auto* playerSheet = C->TryGetComponent<game::component::SpriteSheet>(player);

            if (!transform)
            {
                continue;
            }

            lastSafePositions.try_emplace(player, *transform);

            if (!playerSheet)
            {
                continue;
            }

            auto playerSize = getSpriteSize(*playerSheet);
            if (!playerSize.has_value())
            {
                continue;
            }

            float queryWidth  = playerSize->first + 64.f;
            float queryHeight = playerSize->second + 64.f;

            auto nearbyEntities = spatialGrid.getEntitiesInRange(*transform, queryWidth, queryHeight);

            bool collisionDetected = false;
            bool resolutionFailed  = false;

            for (auto obstacle : nearbyEntities)
            {
                if (!C->HasComponent<game::component::ObstacleTag>(obstacle))
                {
                    continue;
                }

                auto* obstacleTransform = C->TryGetComponent<game::component::Transform2D>(obstacle);
                auto* obstacleSheet     = C->TryGetComponent<game::component::SpriteSheet>(obstacle);

                if (!obstacleTransform || !obstacleSheet)
                {
                    continue;
                }

                int  iteration   = 0;
                bool hitObstacle = false;

                while (iteration < 6)
                {
                    auto playerAABBOpt   = computeAABB(*transform, *playerSheet);
                    auto obstacleAABBOpt = computeAABB(*obstacleTransform, *obstacleSheet);

                    if (!playerAABBOpt.has_value() || !obstacleAABBOpt.has_value())
                    {
                        break;
                    }

                    if (!areAABBsColliding(*playerAABBOpt, *obstacleAABBOpt))
                    {
                        break;
                    }

                    hitObstacle = true;

                    if (!resolveCollision(*transform, *playerSheet, *obstacleTransform, *obstacleSheet))
                    {
                        resolutionFailed = true;
                        break;
                    }

                    iteration++;
                }

                if (resolutionFailed)
                {
                    break;
                }

                if (hitObstacle)
                {
                    collisionDetected = true;

                    auto playerAABBOpt   = computeAABB(*transform, *playerSheet);
                    auto obstacleAABBOpt = computeAABB(*obstacleTransform, *obstacleSheet);
                    if (playerAABBOpt.has_value() && obstacleAABBOpt.has_value() &&
                        areAABBsColliding(*playerAABBOpt, *obstacleAABBOpt))
                    {
                        resolutionFailed = true;
                        break;
                    }
                }
            }

            if (resolutionFailed)
            {
                auto it = lastSafePositions.find(player);
                if (it != lastSafePositions.end())
                {
                    *transform = it->second;
                }

                if (auto* velocity = C->TryGetComponent<game::component::Velocity>(player))
                {
                    velocity->vx = 0.f;
                    velocity->vy = 0.f;
                }
                continue;
            }

            if (collisionDetected)
            {
                if (auto* velocity = C->TryGetComponent<game::component::Velocity>(player))
                {
                    velocity->vx = 0.f;
                    velocity->vy = 0.f;
                }
            }

            lastSafePositions[player] = *transform;
        }
    }

  private:
    struct AABB
    {
        float left;
        float right;
        float top;
        float bottom;
    };

    std::optional<std::pair<float, float>> getSpriteSize(const game::component::SpriteSheet& sprite) const
    {
        if (sprite.cols <= 0 || sprite.rows <= 0)
        {
            return std::nullopt;
        }

        float frameWidth  = static_cast<float>(sprite.imageW) / static_cast<float>(sprite.cols);
        float frameHeight = static_cast<float>(sprite.imageH) / static_cast<float>(sprite.rows);

        float width  = frameWidth * sprite.scale;
        float height = frameHeight * sprite.scale;

        if (width <= 0.f || height <= 0.f)
        {
            return std::nullopt;
        }

        return std::make_pair(width, height);
    }

    void buildSpatialGrid()
    {
        spatialGrid.clear();

        auto obstacles = C->GetEntitiesWithComponent<game::component::ObstacleTag>();

        for (auto obstacle : obstacles)
        {
            auto* transform = C->TryGetComponent<game::component::Transform2D>(obstacle);
            auto* sheet     = C->TryGetComponent<game::component::SpriteSheet>(obstacle);

            if (!transform || !sheet)
            {
                continue;
            }

            auto size = getSpriteSize(*sheet);
            if (!size.has_value())
            {
                continue;
            }

            spatialGrid.addEntity(obstacle, *transform, size->first, size->second);
        }
    }

    std::optional<AABB> computeAABB(const game::component::Transform2D& transform, const game::component::SpriteSheet& sprite) const
    {
        auto sizeOpt = getSpriteSize(sprite);
        if (!sizeOpt.has_value())
        {
            return std::nullopt;
        }

        float halfWidth  = sizeOpt->first * 0.5f;
        float halfHeight = sizeOpt->second * 0.5f;

        return AABB{
            transform.x - halfWidth,
            transform.x + halfWidth,
            transform.y - halfHeight,
            transform.y + halfHeight,
        };
    }

    bool areAABBsColliding(const AABB& a, const AABB& b) const
    {
        bool separated = (a.right < b.left) || (a.left > b.right) || (a.bottom < b.top) || (a.top > b.bottom);
        return !separated;
    }

    bool resolveCollision(game::component::Transform2D&                   playerPos,
                          const game::component::SpriteSheet&             playerSheet,
                          const game::component::Transform2D&             obstaclePos,
                          const game::component::SpriteSheet&             obstacleSheet)
    {
        auto playerAABBOpt   = computeAABB(playerPos, playerSheet);
        auto obstacleAABBOpt = computeAABB(obstaclePos, obstacleSheet);

        if (!playerAABBOpt.has_value() || !obstacleAABBOpt.has_value())
        {
            return false;
        }

        const auto& playerAABB   = *playerAABBOpt;
        const auto& obstacleAABB = *obstacleAABBOpt;

        float overlapX = std::min(playerAABB.right, obstacleAABB.right) - std::max(playerAABB.left, obstacleAABB.left);
        float overlapY = std::min(playerAABB.bottom, obstacleAABB.bottom) - std::max(playerAABB.top, obstacleAABB.top);

        if (overlapX <= 0.f || overlapY <= 0.f)
        {
            return false;
        }

        const float padding = 1.0f;

        if (overlapX < overlapY)
        {
            if (playerPos.x < obstaclePos.x)
            {
                playerPos.x -= overlapX + padding;
            }
            else
            {
                playerPos.x += overlapX + padding;
            }
        }
        else
        {
            if (playerPos.y < obstaclePos.y)
            {
                playerPos.y -= overlapY + padding;
            }
            else
            {
                playerPos.y += overlapY + padding;
            }
        }

        return true;
    }

    void cleanupOrphanedPlayers()
    {
        for (auto it = lastSafePositions.begin(); it != lastSafePositions.end();)
        {
            if (mEntities.find(it->first) == mEntities.end())
            {
                it = lastSafePositions.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    std::unordered_map<engine::Entity, game::component::Transform2D> lastSafePositions{};
};
