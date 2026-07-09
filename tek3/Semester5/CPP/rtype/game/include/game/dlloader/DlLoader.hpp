/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** DlLoader
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "engine/eventBus/EventBus.hpp"
#include "game/core/IGame.hpp"
#include "game/exception/DlLoaderException.hpp"
#include "renderer/IRenderer.hpp"

#ifdef _WIN32
    
    #include <windows.h>
    using LibHandle = HMODULE;
#else
    #include <dlfcn.h>
    using LibHandle = void*;
#endif

#include <memory>
#include <stdexcept>
#include <string>

namespace game::dlloader
{

    template <typename T>
    class DLLoader
    {
      public:
        explicit DLLoader(const std::string& libPath)
        {
#ifdef _WIN32
            handle = LoadLibraryA(libPath.c_str());
            if (!handle)
            {
                THROW_DLLOADER_EXCEPTION("Library loading failed: " + std::to_string(GetLastError()));
            }
#else
            handle = dlopen(libPath.c_str(), RTLD_NOW);
            if (!handle)
            {
                THROW_DLLOADER_EXCEPTION("Library loading failed: " + std::string(dlerror()));
            }
#endif
        }

        ~DLLoader()
        {
            if (handle)
            {
#ifdef _WIN32
                FreeLibrary(handle);
#else
                dlclose(handle);
#endif
            }
        }

        T* createGame(engine::Coordinator& eng, renderer::IRenderer& r,
                      std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>> knownBuses,
                      const std::string&                                                           symbol = "createGame")
        {
            void* sym = nullptr;

#ifdef _WIN32
            sym = reinterpret_cast<void*>(GetProcAddress(handle, symbol.c_str()));
            if (!sym)
            {
                THROW_DLLOADER_EXCEPTION("Symbol loading failed: " + std::to_string(GetLastError()));
            }
#else
            sym = dlsym(handle, symbol.c_str());
            if (!sym)
            {
                THROW_DLLOADER_EXCEPTION("Symbol loading failed: " + std::string(dlerror()));
            }
#endif

            using CreateFunc    = T* (*) (engine::Coordinator&, renderer::IRenderer&, std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>>);
            auto createInstance = reinterpret_cast<CreateFunc>(sym);

            T* instance = createInstance(eng, r, knownBuses);
            if (!instance)
            {
                THROW_DLLOADER_EXCEPTION("Failed to create instance of type " + std::string(typeid(T).name()));
            }
            return instance;
        }

      private:
        LibHandle handle;
    };

} // namespace game::dlloader