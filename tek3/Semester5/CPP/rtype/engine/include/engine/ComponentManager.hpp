/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ComponentManager.hpp
*/

#pragma once

#include "ComponentArray.hpp"
#include "Types.hpp"
#include "exception/ComponentNotFoundException.hpp"
#include "exception/EngineException.hpp"

#include <cassert>
#include <memory>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>

namespace engine
{
    class ComponentManager
    {
      public:
        /**
         * Register a new component type T.
         * @tparam T The type of the component to register
         */
        template <typename T>
        void RegisterComponent()
        {
            std::type_index tn = std::type_index(typeid(T));
            assert(mTypes.find(tn) == mTypes.end()); // Ensure the component type is not already registered
            mTypes[tn]  = mNext++;
            mArrays[tn] = std::make_shared<ComponentArray<T>>();
        }

        /**
         * Get the component type associated with a component type T.
         * @tparam T The type of the component
         * @return The component type ID
         */
        template <typename T>
        ComponentType GetComponentType()
        {
            std::type_index ti(typeid(T));
            ASSERT_COMPONENT_EXISTS(mTypes.find(ti) != mTypes.end(), std::to_string(ti.hash_code()));
            return mTypes[ti];
        }

        /**
         * Add a component instance for an entity
         * @tparam T The type of the component
         * @param e entity to associate the component with
         * @param c component instance to insert
         */
        template <typename T>
        void AddComponent(Entity e, const T& c)
        {
            GetArray<T>()->InsertData(e, c);
        }

        /**
         * Remove the component instance associated with an entity
         * @tparam T The type of the component
         * @param e entity whose component instance to remove
         */
        template <typename T>
        void RemoveComponent(Entity e)
        {
            GetArray<T>()->RemoveData(e);
        }

        /**
         * Get the component instance associated with an entity
         * @tparam T The type of the component
         * @param e entity whose component instance to get
         * @return reference to the component instance
         */
        template <typename T>
        T& GetComponent(Entity e)
        {
            return GetArray<T>()->GetData(e);
        }

        /**
         * Try to get the component instance associated with an entity
         * @tparam T The type of the component
         * @param e entity whose component instance to get
         * @return pointer to the component instance, or nullptr if not found
         */
        template <typename T>
        T* TryGetComponent(Entity e)
        {
            return GetArray<T>()->TryGetData(e);
        }

        /**
         * Check if an entity has a component instance associated with it
         * @tparam T The type of the component
         * @param e entity to check
         * @return true if the entity has a component instance, false otherwise
         */
        template <typename T>
        bool HasComponent(Entity e) const
        {
            std::type_index ti(typeid(T));
            auto            it = mArrays.find(ti);
            if (it == mArrays.end())
            {
                return false;
            }
            return std::static_pointer_cast<ComponentArray<T>>(it->second)->Has(e);
        }

        /**
         * Handle entity destruction by removing its component instances
         * @param e entity that was destroyed
         */
        void EntityDestroyed(Entity e)
        {
            for (auto& kv : mArrays)
            {
                kv.second->EntityDestroyed(e);
            }
        }

        /**
         * Get the component array associated with a component type T.
         * @tparam T The type of the component
         * @return The component array for the specified type
         */
        template <typename T>
        std::shared_ptr<ComponentArray<T>> GetArray()
        {
            std::type_index ti(typeid(T));
            ASSERT_COMPONENT_EXISTS(mTypes.find(ti) != mTypes.end(), std::to_string(ti.hash_code()));
            return std::static_pointer_cast<ComponentArray<T>>(mArrays[ti]);
        }

      private:
        std::unordered_map<std::type_index, ComponentType>                    mTypes{};  // Map from type name to component type ID
        std::unordered_map<std::type_index, std::shared_ptr<IComponentArray>> mArrays{}; // Map from type name to component array
        ComponentType                                                         mNext = 0; // Next available component type ID
    };
} // namespace engine
