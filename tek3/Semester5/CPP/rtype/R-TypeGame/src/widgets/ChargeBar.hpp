/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ChargeBar
*/

#pragma once

#include "game/core/InputState.hpp"
#include "renderer/IRenderer.hpp"

#include <chrono>

namespace ui
{
    /** Charge bar UI element
     * Displays charge level from 0 to 3 based on how long the shoot button is held
     */
    class ChargeBar
    {
      public:
        ChargeBar(float x = 50.0f, float y = 50.0f, float width = 250.0f, float height = 25.0f);
        ~ChargeBar() = default;

        void update(const game::core::InputState& in);
        void render(renderer::IRenderer& renderer);

        // Getters
        float getChargeLevel() const
        {
            return chargeLevel;
        }

        int getCurrentChargeLevel() const; // Returns 0-3 for CHARGED_0 to CHARGED_3

        bool isCurrentlyCharging() const
        {
            return isCharging;
        }

        // Setters
        void setPosition(float x, float y);
        void setSize(float width, float height);
        void reset();

      private:
        // Bar properties
        float barX, barY, barWidth, barHeight;

        // Charge state
        float                                          chargeLevel;     // Current charge level (0.0 to 1.0)
        bool                                           isCharging;      // Is player charging
        bool                                           wasShootPressed; // Previous frame shoot state
        std::chrono::high_resolution_clock::time_point chargeStartTime;

        // Constants
        static constexpr float MAX_CHARGE_TIME   = 2000.0f; // 2 seconds for max charge
        static constexpr int   NUM_CHARGE_LEVELS = 4;

        void updateChargeLogic(const game::core::InputState& in);
        void renderBar(renderer::IRenderer& renderer);
        void renderSegments(renderer::IRenderer& renderer);
        void renderLabels(renderer::IRenderer& renderer);
    };
} // namespace ui