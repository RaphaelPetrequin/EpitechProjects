/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ScoreDisplay
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "renderer/IRenderer.hpp"

#include <string>

namespace ui
{
    /**
     * Score display widget: shows the current score with formatting
     */
    class ScoreDisplay
    {
      public:
        ScoreDisplay(float x = 50.0f, float y = 50.0f, float width = 200.0f, float height = 40.0f);
        ~ScoreDisplay() = default;

        void update(engine::Coordinator* coordinator);
        void render(renderer::IRenderer& renderer);

        // Getters
        int getCurrentScore() const
        {
            return currentScore;
        }

        // Setters
        void setPosition(float x, float y);
        void setSize(float width, float height);
        void setScore(int score);

      private:
        // Display properties
        float displayX, displayY, displayWidth, displayHeight;

        // Score state
        int currentScore;

        // Display settings
        static constexpr int SCORE_DIGITS    = 7; // Always show 7 digits
        static constexpr int TITLE_FONT_SIZE = 16;
        static constexpr int SCORE_FONT_SIZE = 24;

        std::string formatScore(int score) const;
        void        renderBackground(renderer::IRenderer& renderer);
        void        renderTitle(renderer::IRenderer& renderer);
        void        renderScore(renderer::IRenderer& renderer);
    };
} // namespace ui