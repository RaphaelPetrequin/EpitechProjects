/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SceneGUI
*/

#pragma once

#include "AScene.hpp"
#include "renderer/IRenderer.hpp"

namespace game::scene
{

    /**
     * SceneGUI class: base class for GUI-only scenes
     * Inherits from AScene and adds renderer reference
     */
    class SceneGUI : public AScene
    {
      private:
        int _sceneID;

      protected:
        renderer::IRenderer& R;

      public:
        SceneGUI(renderer::IRenderer& renderer, SwitchSceneFunction switchScene = nullptr)
            : AScene(switchScene), R(renderer)
        { }

        ~SceneGUI() = default;

        void update(float dt, const core::InputState& in) override = 0;
        void render() override                                     = 0;
        void startScene() override { }

        bool isGuiScene() const override
        {
            return true;
        }

        bool isEcsScene() const override
        {
            return false;
        }
    };

} // namespace game::scene