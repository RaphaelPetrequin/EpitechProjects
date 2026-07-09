#include "Loading.hpp"

#include <iostream>

namespace loading
{

    Loading::Loading(renderer::IRenderer& renderer, SwitchSceneFunction switchScene)
        : SceneGUI(renderer, switchScene)
    {
        // Placeholder for loading-specific initialization if needed
    }

    void Loading::update(float /*dt*/, const game::core::InputState& in)
    {
        // Simple navigation example
        if (in.down)
        {
            selectedItem = (selectedItem + 1) % 3; // Three sample items for now
        }
        if (in.up)
        {
            selectedItem = (selectedItem + 2) % 3;
        }
        // TODO: add selection/validation handling
    }

    void Loading::render()
    {
        R.drawGui();
        // _switchScene(ScenesEnum::LOADING);
    }

} // namespace loading
