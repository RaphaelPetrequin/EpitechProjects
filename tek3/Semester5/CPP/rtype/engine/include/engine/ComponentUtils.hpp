/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ComponentUtils
*/

#pragma once

#include "Coordinator.hpp"
#include "IComponentArray.hpp"
#include "Types.hpp"

#include <array>
#include <cassert>
#include <iostream>
#include <unordered_map>

namespace engine
{
    class ComponentUtils
    {
      public:
        static bool broadFastCheck(game::component::Transform2D* aPos, game::component::Transform2D* bPos)
        {
            float dx     = aPos->x - bPos->x;
            float dy     = aPos->y - bPos->y;
            float distSq = dx * dx + dy * dy;

            float maxRange = 150.f;
            if (distSq > maxRange * maxRange)
            {
                return false;
            }
            return true;
        }

        /**
         * Check if two entities are colliding based on their Transform2D and Sprite components
         * @param aPos Transform2D of the first entity
         * @param aSize SpriteSheet of the first entity
         * @param bPos Transform2D of the second entity
         * @param bSize SpriteSheet of the second entity
         * @param xMargin Optional margin to reduce collision box width
         * @param yMargin Optional margin to reduce collision box height
         * @return true if the entities are colliding, false otherwise
         */
        static bool areColliding(game::component::Transform2D* aPos, game::component::SpriteSheet* aSize,
                                 game::component::Transform2D* bPos, game::component::SpriteSheet* bSize,
                                 float xMargin = 0.f, float yMargin = 0.f)
        {
            if (!broadFastCheck(aPos, bPos))
            {
                return false;
            }
            // Frame dimensions with scale
            float aWidth  = (aSize->imageW / aSize->cols) * aSize->scale;
            float aHeight = (aSize->imageH / aSize->rows) * aSize->scale;
            float bWidth  = (bSize->imageW / bSize->cols) * bSize->scale;
            float bHeight = (bSize->imageH / bSize->rows) * bSize->scale;

            // AABB from center-based coords
            float aLeft   = aPos->x - aWidth / 2.0f;
            float aRight  = aPos->x + aWidth / 2.0f;
            float aTop    = aPos->y - aHeight / 2.0f;
            float aBottom = aPos->y + aHeight / 2.0f;

            float bLeft   = bPos->x - bWidth / 2.0f;
            float bRight  = bPos->x + bWidth / 2.0f;
            float bTop    = bPos->y - bHeight / 2.0f;
            float bBottom = bPos->y + bHeight / 2.0f;

            // Overlap check (Axis-Aligned Bounding Box)
            bool overlap = !(
                (aRight - xMargin < bLeft) || // a is too far left
                (aLeft + xMargin > bRight) || // a is too far right
                (aBottom - yMargin < bTop) || // a is too high
                (aTop + yMargin > bBottom)    // a is too low
            );

            return overlap;
        }

        /**
         * Check if two entities are colliding based on their Transform2D and Sprite components
         * @param C Reference to the Coordinator
         * @param a First entity
         * @param b Second entity
         * @return true if the entities are colliding, false otherwise
         */
        static bool areEntityColliding(Coordinator& C, Entity a, Entity b, float xMargin = 0.f, float yMargin = 0.f)
        {
            if (a == b)
            {
                return false;
            }

            auto* aPos  = C.TryGetComponent<game::component::Transform2D>(a);
            auto* bPos  = C.TryGetComponent<game::component::Transform2D>(b);
            auto* aSize = C.TryGetComponent<game::component::SpriteSheet>(a);
            auto* bSize = C.TryGetComponent<game::component::SpriteSheet>(b);

            if (!aPos || !bPos || !aSize || !bSize)
            {
                return false;
            }
            return areColliding(aPos, aSize, bPos, bSize, xMargin, yMargin);
        }
    };
} // namespace engine
