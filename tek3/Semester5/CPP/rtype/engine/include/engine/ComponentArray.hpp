/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ComponentArray.hpp
*/

#pragma once

#include "IComponentArray.hpp"
#include "Types.hpp"
#include "exception/ComponentNotFoundException.hpp"
#include "exception/EngineException.hpp"

#include <array>
#include <cassert>
#include <unordered_map>

namespace engine
{
    template <typename T>
    class ComponentArray : public IComponentArray
    {
      public:
        /**
         * Insert a component instance for an entity
         * @param e entity to associate the component with
         * @param c component instance to insert
         */
        void InsertData(Entity e, const T& c)
        {
            assert(mE2I.find(e) == mE2I.end());
            size_t idx = mSize;
            mE2I[e]    = idx;
            mI2E[idx]  = e;
            mData[idx] = c;
            ++mSize;
        }

        /**
         * Remove the component instance associated with an entity
         * @param e entity whose component instance to remove
         */
        void RemoveData(Entity e)
        {
            assert(mE2I.find(e) != mE2I.end());
            size_t idx = mE2I[e], last = mSize - 1;
            mData[idx] = mData[last];
            Entity el  = mI2E[last];
            mE2I[el]   = idx;
            mI2E[idx]  = el;
            mE2I.erase(e);
            mI2E.erase(last);
            --mSize;
        }

        /**
         * Get the component instance associated with an entity
         * @param e entity whose component instance to get
         * @return reference to the component instance
         */
        T& GetData(Entity e)
        {
            ASSERT_COMPONENT_EXISTS(mE2I.find(e) != mE2I.end(), std::to_string(e));
            return mData[mE2I[e]];
        }

        /**
         * Try to get the component instance associated with an entity
         * @param e entity whose component instance to get
         * @return pointer to the component instance, or nullptr if not found
         */
        T* TryGetData(Entity e)
        {
            if (mE2I.find(e) == mE2I.end())
                return nullptr;
            return &mData[mE2I[e]];
        }

        /**
         * Check if an entity has a component instance associated with it
         * @param e entity to check
         * @return true if the entity has a component instance, false otherwise
         */
        bool Has(Entity e) const
        {
            return mE2I.find(e) != mE2I.end();
        }

        /**
         * Handle entity destruction by removing its component instance if it exists
         * @param e entity that was destroyed
         */
        void EntityDestroyed(Entity e) override
        {
            if (mE2I.find(e) != mE2I.end())
            {
                RemoveData(e);
            }
        }

      private:
        std::array<T, MAX_ENTITIES>        mData{}; // Packed array of component instances
        std::unordered_map<Entity, size_t> mE2I;    // Entity to index map
        std::unordered_map<size_t, Entity> mI2E;    // Index to entity map
        size_t                             mSize{}; // Total size of valid entries in the array
    };
} // namespace engine
