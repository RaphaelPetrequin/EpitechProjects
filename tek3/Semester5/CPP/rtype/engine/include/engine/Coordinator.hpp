/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Coordinator.hpp
*/

#pragma once

#include "ComponentManager.hpp"
#include "EntityManager.hpp"
#include "SystemManager.hpp"
#include "Types.hpp"

#include <memory>
#include <utility>

namespace engine
{
    class Coordinator
    {
      public:
        /**
         * Constructor, creates the internal managers
         */
        Coordinator()
        {
            mEnt = std::make_unique<EntityManager>();
            mCmp = std::make_unique<ComponentManager>();
            mSys = std::make_unique<SystemManager>();
        }

        /**
         * Create a new entity
         * @return The ID of the newly created entity
         */
        Entity CreateEntity()
        {
            return mEnt->CreateEntity();
        }

        /**
         * Destroy an entity and remove all its components
         * @param e entity to destroy
         */
        void DestroyEntity(Entity e)
        {
            mEnt->DestroyEntity(e);
            mCmp->EntityDestroyed(e);
            mSys->EntityDestroyed(e);
        }

        /**
         * Register a new component type T.
         * @tparam T The type of the component to register
         */
        template <typename T>
        void RegisterComponent()
        {
            mCmp->RegisterComponent<T>();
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
            mCmp->AddComponent<T>(e, c);
            auto s = mEnt->GetSignature(e);
            s.set(mCmp->GetComponentType<T>(), true);
            mEnt->SetSignature(e, s);
            mSys->EntitySignatureChanged(e, s);
        }

        /**
         * Remove the component instance associated with an entity
         * @tparam T The type of the component
         * @param e entity whose component instance to remove
         */
        template <typename T>
        void RemoveComponent(Entity e)
        {
            mCmp->RemoveComponent<T>(e);
            auto s = mEnt->GetSignature(e);
            s.set(mCmp->GetComponentType<T>(), false);
            mEnt->SetSignature(e, s);
            mSys->EntitySignatureChanged(e, s);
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
            return mCmp->GetComponent<T>(e);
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
            return mCmp->TryGetComponent<T>(e);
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
            return mCmp->HasComponent<T>(e);
        }

        /**
         * Get the component type associated with a component type T.
         * @tparam T The type of the component
         * @return The component type ID
         */
        template <typename T>
        ComponentType GetComponentType()
        {
            return mCmp->GetComponentType<T>();
        }

        /**
         * Remove all entities from the coordinator
         */
        void removeAllEntities()
        {
            for (Entity e = 0; e < MAX_ENTITIES; ++e)
            {
                if(mEnt->GetSignature(e).any())
                {
                    DestroyEntity(e);
                }
            }
        }

        /**
         * Get a list of all entities that have a component of type T
         * @tparam T The type of the component
         * @return A vector of entity IDs that have the component
         */
        template <typename T>
        std::vector<Entity> GetEntitiesWithComponent()
        {
            std::vector<Entity> entities;
            for (Entity e = 0; e < MAX_ENTITIES; ++e)
            {
                if (mEnt->GetSignature(e).test(mCmp->GetComponentType<T>()))
                {
                    entities.push_back(e);
                }
            }
            return entities;
        }

        /**
         * Get the component array associated with a component type T.
         * @tparam T The type of the component
         * @return Pointer to the component array
         */
        template <typename T>
        std::shared_ptr<ComponentArray<T>> GetComponentArray()
        {
            return mCmp->GetArray<T>();
        }

        /**
         * Register a new system type T.
         * @tparam T The type of the system to register
         * @tparam Args The types of the constructor arguments
         * @param args The constructor arguments
         * @return A shared pointer to the newly created system
         */
        template <typename T, typename... Args>
        std::shared_ptr<T> RegisterSystem(Args&&... args)
        {
            return mSys->RegisterSystem<T>(std::forward<Args>(args)...);
        }

        /**
         * Get a system of type T.
         * @tparam T The type of the system
         * @return A shared pointer to the system
         */
        template <typename T>
        std::shared_ptr<T> GetSystem()
        {
            return mSys->GetSystem<T>();
        }

        /**
         * Set the signature for a system type T.
         * @tparam T The type of the system
         * @param s The signature to set
         */
        template <typename T>
        void SetSystemSignature(Signature s)
        {
            mSys->SetSignature<T>(s);
        }

      private:
        std::unique_ptr<EntityManager>    mEnt; // Instance of the entity manager
        std::unique_ptr<ComponentManager> mCmp; // Instance of the component manager
        std::unique_ptr<SystemManager>    mSys; // Instance of the system manager
    };
} // namespace engine
