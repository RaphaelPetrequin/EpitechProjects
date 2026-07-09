/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ChargeBar
*/

#include "ChargeBar.hpp"

#include "renderer/IRenderer.hpp"

#include <algorithm>
#include <cstdio>

namespace ui
{
    /**
     * Constructor
     * @param x X position of the charge bar
     * @param y Y position of the charge bar
     * @param width Width of the charge bar
     * @param height Height of the charge bar
     */
    ChargeBar::ChargeBar(float x, float y, float width, float height)
        : barX(x), barY(y), barWidth(width), barHeight(height), chargeLevel(0.0f), isCharging(false), wasShootPressed(false)
    {
    }

    /**
     * Update the charge bar state based on input
     * @param in Current input state
     */
    void ChargeBar::update(const game::core::InputState& in)
    {
        updateChargeLogic(in);
    }

    /**
     * Render the charge bar using the provided renderer
     * @param renderer Reference to the renderer
     */
    void ChargeBar::render(renderer::IRenderer& renderer)
    {
        renderBar(renderer);
        renderSegments(renderer);
        renderLabels(renderer);
    }

    /**
     * Get the current charge level as an integer (0-3)
     * @return Current charge level (0-3)
     */
    int ChargeBar::getCurrentChargeLevel() const
    {
        if (chargeLevel >= 0.875f)
            return 3; // CHARGED_3
        else if (chargeLevel >= 0.625f)
            return 2; // CHARGED_2
        else if (chargeLevel >= 0.375f)
            return 1; // CHARGED_1
        else if (chargeLevel >= 0.125f)
            return 0; // CHARGED_0
        return 0;     // Default to CHARGED_0
    }

    /** Set the position of the charge bar
     * @param x New X position
     * @param y New Y position
     */
    void ChargeBar::setPosition(float x, float y)
    {
        barX = x;
        barY = y;
    }

    /** Set the size of the charge bar
     * @param width New width
     * @param height New height
     */
    void ChargeBar::setSize(float width, float height)
    {
        barWidth  = width;
        barHeight = height;
    }

    /**
     * Reset the charge bar to initial state
     */
    void ChargeBar::reset()
    {
        chargeLevel     = 0.0f;
        isCharging      = false;
        wasShootPressed = false;
    }

    /**
     * Update the charge logic based on input
     * @param in Current input state
     */
    void ChargeBar::updateChargeLogic(const game::core::InputState& in)
    {
        // Start charging when shoot button is pressed
        if (in.shoot && !wasShootPressed)
        {
            chargeStartTime = std::chrono::high_resolution_clock::now();
            isCharging      = true;
        }

        // Update charge level while charging
        if (isCharging && in.shoot)
        {
            auto now            = std::chrono::high_resolution_clock::now();
            auto chargeDuration = std::chrono::duration_cast<std::chrono::milliseconds>(now - chargeStartTime).count();

            // Calculate charge level (0.0 to 1.0 over MAX_CHARGE_TIME milliseconds)
            chargeLevel = std::min(1.0f, chargeDuration / MAX_CHARGE_TIME);
        }

        // Reset when button is released
        if (!in.shoot && isCharging)
        {
            isCharging  = false;
            chargeLevel = 0.0f;
        }

        wasShootPressed = in.shoot;
    }

    /**
     * Render the background bar
     * @param renderer Reference to the renderer
     */
    void ChargeBar::renderBar(renderer::IRenderer& renderer)
    {
        renderer.drawProgressBar(barX, barY, barWidth, barHeight, chargeLevel, 0.0f, 1.0f);
    }

    /**
     * Render the charge level segments and markers
     * @param renderer Reference to the renderer
     */
    void ChargeBar::renderSegments(renderer::IRenderer& renderer)
    {
        const float segmentWidth   = barWidth / NUM_CHARGE_LEVELS;
        const float segmentSpacing = 2.0f;
        const float markerWidth    = 2.0f;
        const float markerHeight   = barHeight + 10.0f;

        // Colors for each charge level
        renderer::Color segmentColors[] = {
            {0, 255, 0, 255},   // GREEN - Level 1
            {255, 255, 0, 255}, // YELLOW - Level 2
            {255, 165, 0, 255}, // ORANGE - Level 3
            {255, 0, 0, 255}    // RED - Level 4 (MAX)
        };

        for (int i = 0; i < NUM_CHARGE_LEVELS; i++)
        {
            float markerX          = barX + (i + 1) * segmentWidth;
            float segmentThreshold = (float) (i + 1) / NUM_CHARGE_LEVELS;

            // Draw segment marker
            renderer::Color markerColor = (chargeLevel >= segmentThreshold) ? segmentColors[i] : renderer::Color{128, 128, 128, 255}; // LIGHTGRAY
            renderer.drawRectangle(markerX - markerWidth / 2, barY - 5, markerWidth, markerHeight, markerColor);
        }
    }

    /**
     * Render the labels and current charge percentage
     * @param renderer Reference to the renderer
     */
    void ChargeBar::renderLabels(renderer::IRenderer& renderer)
    {
        // Title
        renderer.drawText("CHARGE LEVEL", barX, barY - 20, 12, renderer::Color{255, 255, 255, 255});

        // Segment labels
        const char* levelLabels[] = {"1", "2", "4", "MAX POWER"};
        const float segmentWidth  = barWidth / NUM_CHARGE_LEVELS;

        for (int i = 0; i < NUM_CHARGE_LEVELS; i++)
        {
            float labelX = barX + (i + 0.5f) * segmentWidth;
            renderer.drawText(levelLabels[i], labelX, barY + barHeight + 5, 10, renderer::Color{255, 255, 255, 255});
        }

        // Current charge percentage (only when charging)
        if (isCharging)
        {
            char chargeText[32];
            snprintf(chargeText, sizeof(chargeText), "%.0f%%", chargeLevel * 100);
            renderer.drawText(chargeText, barX + barWidth + 10, barY + 5, 12, renderer::Color{255, 255, 255, 255});
        }
    }
} // namespace ui