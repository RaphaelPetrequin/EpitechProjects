/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** StageDisplay
*/

#include "StageDisplay.hpp"

namespace ui
{
    StageDisplay::StageDisplay(float x, float y, float width, float height)
        : displayX(x), displayY(y), displayWidth(width), displayHeight(height), stageName("CLASSIC"), currentPhase(GamePhase::TRAVEL), bossName("UNKNOWN")
    {
    }

    void StageDisplay::render(renderer::IRenderer& renderer)
    {
        renderBackground(renderer);
        renderStageInfo(renderer);
    }

    void StageDisplay::setPosition(float x, float y)
    {
        displayX = x;
        displayY = y;
    }

    void StageDisplay::setSize(float width, float height)
    {
        displayWidth  = width;
        displayHeight = height;
    }

    void StageDisplay::setStageName(const std::string& name)
    {
        stageName = name;
    }

    void StageDisplay::setPhase(GamePhase phase)
    {
        currentPhase = phase;
    }

    void StageDisplay::setBossName(const std::string& name)
    {
        bossName = name;
    }

    std::string StageDisplay::getPhaseText() const
    {
        switch (currentPhase)
        {
            case GamePhase::TRAVEL:
                return "SPACE TRAVEL";
            case GamePhase::BOSS_FIGHT:
                return bossName + "'S SPACESHIP";
            default:
                return "UNKNOWN PHASE";
        }
    }

    void StageDisplay::renderBackground(renderer::IRenderer& renderer)
    {
        // Draw a subtle background rectangle
        renderer::Color backgroundColor = {30, 20, 20, 200}; // Dark red/black with transparency
        renderer.drawRectangle(displayX - 5, displayY - 5, displayWidth + 10, displayHeight + 10, backgroundColor);

        // Draw border
        renderer::Color borderColor = {150, 100, 100, 255};                                               // Light red border
        renderer.drawRectangle(displayX - 2, displayY - 2, displayWidth + 4, 2, borderColor);             // Top
        renderer.drawRectangle(displayX - 2, displayY + displayHeight, displayWidth + 4, 2, borderColor); // Bottom
        renderer.drawRectangle(displayX - 2, displayY - 2, 2, displayHeight + 4, borderColor);            // Left
        renderer.drawRectangle(displayX + displayWidth, displayY - 2, 2, displayHeight + 4, borderColor); // Right
    }

    void StageDisplay::renderStageInfo(renderer::IRenderer& renderer)
    {
        // Stage name on the left
        float stageX = displayX + 10.0f;
        float stageY = displayY + 5.0f;

        renderer::Color stageColor = {255, 100, 100, 255}; // Light red for stage name
        renderer.drawText(stageName.c_str(), stageX, stageY, STAGE_FONT_SIZE, stageColor);

        // Phase info below stage name
        std::string phaseText = getPhaseText();
        float       phaseX    = displayX + 10.0f;
        float       phaseY    = displayY + displayHeight - 18.0f; // Near bottom of the widget

        renderer::Color phaseColor = {255, 255, 255, 255}; // White for phase text
        renderer.drawText(phaseText.c_str(), phaseX, phaseY, PHASE_FONT_SIZE, phaseColor);

        // Optional: Add a separator line between stage and phase
        renderer::Color separatorColor = {120, 120, 120, 255}; // Gray separator
        renderer.drawRectangle(displayX + 8, displayY + displayHeight / 2, displayWidth - 16, 1, separatorColor);
    }
} // namespace ui