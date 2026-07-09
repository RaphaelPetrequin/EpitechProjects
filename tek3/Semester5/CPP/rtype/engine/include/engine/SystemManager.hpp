/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SystemManager.hpp
*/

#pragma once

#include "ISystem.hpp"
#include "Types.hpp"

#include <cassert>
#include <memory>
#include <typeinfo>
#include <unordered_map>
#include <utility>

namespace engine
{
    class SystemManager
    {
      public:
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
            const char* tn = typeid(T).name();
            assert(mSystems.find(tn) == mSystems.end());
            auto s       = std::make_shared<T>(std::forward<Args>(args)...);
            mSystems[tn] = std::static_pointer_cast<ISystem>(s);
            return s;
        }

        /**
         * Get a system of type T.
         * @tparam T The type of the system
         * @return A shared pointer to the system
         */
        template <typename T>
        std::shared_ptr<T> GetSystem()
        {
            const char* tn = typeid(T).name();
            assert(mSystems.find(tn) != mSystems.end());
            return std::static_pointer_cast<T>(mSystems[tn]);
        }

        /**
         * Set the signature for a system type T.
         * @tparam T The type of the system
         * @param sig The signature to set
         */
        template <typename T>
        void SetSignature(Signature sig)
        {
            const char* tn = typeid(T).name();
            assert(mSystems.find(tn) != mSystems.end());
            mSigs[tn] = sig;
        }

        /**
         * Handle entity destruction by removing it from all systems
         * @param e entity that was destroyed
         */
        void EntityDestroyed(Entity e)
        {
            for (auto& kv : mSystems)
            {
                kv.second->mEntities.erase(e);
            }
        }

        /**
         * Handle entity signature change by updating its membership in systems
         * @param e entity whose signature changed
         * @param es new signature of the entity
         */
        void EntitySignatureChanged(Entity e, Signature es)
        {
            for (auto& kv : mSystems)
            {
                auto sig = mSigs[kv.first];
                if ((es & sig) == sig)
                {
                    kv.second->mEntities.insert(e);
                }
                else
                {
                    kv.second->mEntities.erase(e);
                }
            }
        }

      private:
        std::unordered_map<const char*, Signature>                mSigs{};    // Map from type name to system signature
        std::unordered_map<const char*, std::shared_ptr<ISystem>> mSystems{}; // Map from type name to system instance
    };
} // namespace engine
