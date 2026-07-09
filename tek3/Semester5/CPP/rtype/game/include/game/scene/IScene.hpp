/*
** EPITECH PROJECT, 2025
** rtype
** File description:
** IScene
*/

#pragma once

#include "game/core/InputState.hpp"
#include "game/core/RenderPass.hpp"
#include "renderer/IRenderer.hpp"

#include <functional>

namespace game::scene
{
    /**
     * IScene interface: defines the basic scene structure
     * update(dt, in)   update the scene state with delta time and input state
     * render()         render the scene state
     */
    class IScene
    {
      public:
        using SwitchSceneFunction = std::function<void(int sceneID)>;

        IScene(SwitchSceneFunction switchScene = nullptr)
        {
            (void) switchScene;
        }

        virtual ~IScene() = default;

        virtual void update(float dt, const core::InputState& in)                               = 0;
        virtual void update(float dt, const std::unordered_map<unsigned, core::InputState>& in) = 0;
        virtual void render()                                                                   = 0;

        virtual bool isGuiScene() const
        {
            return false;
        }

        virtual bool isEcsScene() const
        {
            return false;
        }
    };

} // namespace game::scene