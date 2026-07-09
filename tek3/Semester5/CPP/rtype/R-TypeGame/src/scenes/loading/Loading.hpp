#pragma once
#include "../ScenesEnum.hpp"
#include "game/scene/SceneGUI.hpp"

namespace loading
{
    /**
     * Loading scene placeholder that can display transitions between stages.
     */
    class Loading : public game::scene::SceneGUI
    {
      public:
        /**
         * Construct the loading scene.
         * @param renderer Renderer used to draw UI elements
         * @param switchScene Callback that performs scene transitions
         */
        Loading(renderer::IRenderer& renderer, SwitchSceneFunction switchScene = nullptr);
        ~Loading() = default;

        /**
         * Handle inputs while the loading scene is active.
         * @param dt Delta time since the previous frame
         * @param in Current input state
         */
        void update(float dt, const game::core::InputState& in) override;

        /**
         * Render the loading scene overlay.
         */
        void render() override;

      private:
        // Tracks the currently highlighted menu entry
        int selectedItem = 0;
    };

} // namespace loading
