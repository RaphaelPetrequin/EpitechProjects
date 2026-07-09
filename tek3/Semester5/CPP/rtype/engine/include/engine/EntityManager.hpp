/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityManager.hpp
*/

#pragma once

#include "Types.hpp"

#include <array>
#include <cassert>
#include <queue>

namespace engine
{
    class EntityManager
    {
      public:
        /**
         * Constructor, initializes the available entity IDs queue
         */
        EntityManager()
        {
            for (Entity e = 0; e < MAX_ENTITIES; ++e)
            {
                mAvailable.push(e);
            }
        }

        /**
         * Create a new entity
         * @return The ID of the newly created entity
         */
        Entity CreateEntity()
        {
            assert(mLiving < MAX_ENTITIES);
            Entity id = mAvailable.front();
            mAvailable.pop();
            ++mLiving;
            return id;
        }

        /**
         * Destroy an entity
         * @param e entity to destroy
         */
        void DestroyEntity(Entity e)
        {
            assert(e < MAX_ENTITIES);
            if (mSignatures[e].any()) {
                mSignatures[e].reset();
                mAvailable.push(e);
                --mLiving;
            }
        }

        /**
         * Set the signature for an entity
         * @param e entity whose signature to set
         * @param s signature to set
         */
        void SetSignature(Entity e, Signature s)
        {
            assert(e < MAX_ENTITIES);
            mSignatures[e] = s;
        }

        /**
         * Get the signature for an entity
         * @param e entity whose signature to get
         * @return The signature of the entity
         */
        Signature GetSignature(Entity e) const
        {
            assert(e < MAX_ENTITIES);
            return mSignatures[e];
        }

      private:
        std::queue<Entity>                  mAvailable{};  // Queue of available entity IDs
        std::array<Signature, MAX_ENTITIES> mSignatures{}; // Array of entity signatures
        std::uint32_t                       mLiving{};     // Number of living entities
    };
} // namespace engine
