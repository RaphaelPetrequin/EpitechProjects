/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** StageDisplay
*/

#pragma once

#include "renderer/IRenderer.hpp"

#include <string>

namespace ui
{
    /** Stage display UI element
     * Shows current stage name, phase (Travel or Boss Fight), and boss name if applicable
     */
    enum class GamePhase
    {
        TRAVEL,
        BOSS_FIGHT
    };

    /**
     * Stage display class
     * Displays current stage information including stage name, phase, and boss name
     */
    class StageDisplay
    {
      public:
        StageDisplay(float x = 50.0f, float y = 50.0f, float width = 350.0f, float height = 35.0f);
        ~StageDisplay() = default;

        void render(renderer::IRenderer& renderer);

        // Getters
        const std::string& getStageName() const
        {
            return stageName;
        }

        GamePhase getCurrentPhase() const
        {
            return currentPhase;
        }

        const std::string& getBossName() const
        {
            return bossName;
        }

        // Setters
        void setPosition(float x, float y);
        void setSize(float width, float height);
        void setStageName(const std::string& name);
        void setPhase(GamePhase phase);
        void setBossName(const std::string& name);

      private:
        // Display properties
        float displayX, displayY, displayWidth, displayHeight;

        // Stage info
        std::string stageName;
        GamePhase   currentPhase;
        std::string bossName;
        std::string a;

        // Display settings
        static constexpr int STAGE_FONT_SIZE = 16;
        static constexpr int PHASE_FONT_SIZE = 14;

        std::string getPhaseText() const;
        void        renderBackground(renderer::IRenderer& renderer);
        void        renderStageInfo(renderer::IRenderer& renderer);
    };
} // namespace ui