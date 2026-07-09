/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** System.hpp
*/

#pragma once

#include "ISystem.hpp"
#include "engine/logger/Logger.hpp"
#include "game/core/InputState.hpp"

#include <chrono>
#include <iostream>
#include <set>

namespace engine
{
    template <typename Derived>
    class ASystem : public ISystem
    {
      public:
        template <typename... Args>
        void updateWithLog(Args&&... args)
        {
#ifdef DEBUG
            auto start = std::chrono::high_resolution_clock::now();

            static_cast<Derived*>(this)->updateImpl(std::forward<Args>(args)...);

            auto end = std::chrono::high_resolution_clock::now();
            auto dur = std::chrono::duration<double, std::milli>(end - start).count();
            LOG_DEBUG_TO_PERF_FILE("System [" + std::string(typeid(Derived).name()) + "]:" + std::to_string(dur) + " ms");
#endif
#ifndef DEBUG
            static_cast<Derived*>(this)->updateImpl(std::forward<Args>(args)...);
#endif
        }
    };
} // namespace engine
