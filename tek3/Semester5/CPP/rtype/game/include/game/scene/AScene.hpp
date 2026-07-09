/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AScene
*/

#pragma once

#include "IScene.hpp"

namespace game::scene
{
    /**
     * AScene abstract class: base class for all scenes
     * Inherits from IScene and adds common functionality
     */
    class AScene : public IScene
    {
      public:
        using SwitchSceneFunction = std::function<void(int sceneID)>;

        AScene(SwitchSceneFunction switchScene = nullptr)
            : IScene(switchScene), _switchScene(switchScene), _sceneID(0)
        { }

        virtual ~AScene() = default;

        // Overload for ECS scenes (multiple players)
        virtual void update(float dt, const std::unordered_map<unsigned, core::InputState>& in) override
        {
            (void) dt;
            (void) in;
        } // --- IGNORE ---

        // Overload for GUI scenes (single player/input)
        virtual void update(float dt, const core::InputState& in) = 0;

        virtual void render() = 0;

        virtual void startScene() = 0;

      protected:
        SwitchSceneFunction _switchScene;
        int                 _sceneID;
    };

} // namespace game::scene
