/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ScoreDisplay
*/

#include "ScoreDisplay.hpp"

#include "game/component/IComponents.hpp"

#include <cstdio>
#include <iomanip>
#include <sstream>

namespace ui
{
    /**
     * Constructor
     * @param x X position of the score display
     * @param y Y position of the score display
     * @param width Width of the score display
     * @param height Height of the score display
     */
    ScoreDisplay::ScoreDisplay(float x, float y, float width, float height)
        : displayX(x), displayY(y), displayWidth(width), displayHeight(height), currentScore(0)
    {
    }

    /**
     * Update the score display by fetching the current score from the coordinator
     * @param coordinator Pointer to the engine coordinator
     */
    void ScoreDisplay::update(engine::Coordinator* coordinator)
    {
        // Find the global score entity and get current score
        auto scoreEntities = coordinator->GetEntitiesWithComponent<game::component::Score>();
        if (!scoreEntities.empty())
        {
            auto& score  = coordinator->GetComponent<game::component::Score>(scoreEntities[0]);
            currentScore = score.currentScore;
        }
        else
        {
            currentScore = 0; // Default if no score entity exists
        }
    }

    /**
     * Render the score display using the provided renderer
     * @param renderer Reference to the renderer
     */
    void ScoreDisplay::render(renderer::IRenderer& renderer)
    {
        renderBackground(renderer);
        renderTitle(renderer);
        renderScore(renderer);
    }

    /** Setters for position and size
     * @param x X position
     * @param y Y position
     */
    void ScoreDisplay::setPosition(float x, float y)
    {
        displayX = x;
        displayY = y;
    }

    /** Setters for position and size
     * @param width Width of the display
     * @param height Height of the display
     */
    void ScoreDisplay::setSize(float width, float height)
    {
        displayWidth  = width;
        displayHeight = height;
    }

    /** Set the current score directly (for testing or external updates)
     * @param score New score value
     */
    void ScoreDisplay::setScore(int score)
    {
        currentScore = score;
    }

    /** Format the score as a zero-padded string with SCORE_DIGITS digits
     * @param score Score value to format
     * @return Formatted score string
     */
    std::string ScoreDisplay::formatScore(int score) const
    {
        // Format score to always show SCORE_DIGITS digits with leading zeros
        std::ostringstream oss;
        oss << std::setfill('0') << std::setw(SCORE_DIGITS) << score;
        return oss.str();
    }

    /** Render the background rectangle and border
     * @param renderer Reference to the renderer
     */
    void ScoreDisplay::renderBackground(renderer::IRenderer& renderer)
    {
        // Draw a subtle background rectangle
        renderer::Color backgroundColor = {20, 20, 30, 200}; // Dark blue/black with transparency
        renderer.drawRectangle(displayX - 5, displayY - 5, displayWidth + 10, displayHeight + 10, backgroundColor);

        // Draw border
        renderer::Color borderColor = {100, 100, 150, 255};                                               // Light blue border
        renderer.drawRectangle(displayX - 2, displayY - 2, displayWidth + 4, 2, borderColor);             // Top
        renderer.drawRectangle(displayX - 2, displayY + displayHeight, displayWidth + 4, 2, borderColor); // Bottom
        renderer.drawRectangle(displayX - 2, displayY - 2, 2, displayHeight + 4, borderColor);            // Left
        renderer.drawRectangle(displayX + displayWidth, displayY - 2, 2, displayHeight + 4, borderColor); // Right
    }

    /** Render the "SCORE" title above the score
     * @param renderer Reference to the renderer
     */
    void ScoreDisplay::renderTitle(renderer::IRenderer& renderer)
    {
        const char* title  = "SCORE";
        float       titleX = displayX - 60.0f;
        float       titleY = displayY + (displayHeight / 2.0f) - (TITLE_FONT_SIZE / 2.0f);

        renderer::Color titleColor = {255, 255, 255, 255}; // White
        renderer.drawText(title, titleX, titleY, TITLE_FONT_SIZE, titleColor);
    }

    /** Render the current score with formatting and visual flair
     * @param renderer Reference to the renderer
     */
    void ScoreDisplay::renderScore(renderer::IRenderer& renderer)
    {
        // Format and display the score
        std::string scoreText = formatScore(currentScore);

        // Calculate position to center the score in the display area
        float scoreX = displayX + 15.0f;                                             // Slightly larger margin for the updated format
        float scoreY = displayY + (displayHeight / 2.0f) - (SCORE_FONT_SIZE / 2.0f); // Vertically centered

        // Use a monospace-like appearance with distinctive color
        renderer::Color scoreColor = {128, 128, 128, 255};
        renderer.drawText(scoreText.c_str(), scoreX, scoreY, SCORE_FONT_SIZE, scoreColor);

        // Add some visual flair - draw small dots as separators every 3 digits
        // This makes it easier to read large numbers: 0.123.456 instead of 0123456
        if (currentScore >= 1000)
        {
            renderer::Color dotColor = {180, 180, 180, 255}; // Light gray dots

            // Calculate positions for dots (every 3 digits from right)
            float digitWidth = 14.0f; // Approximate width of each digit

            // Dot after 3rd digit from right (thousands separator)
            if (currentScore >= 1000)
            {
                float dotX = scoreX + (4 * digitWidth) - 2;
                float dotY = scoreY + SCORE_FONT_SIZE - 8;
                renderer.drawText(".", dotX, dotY, 12, dotColor);
            }

            // Dot after 6th digit from right (millions separator)
            if (currentScore >= 1000000)
            {
                float dotX = scoreX + (1 * digitWidth) - 2;
                float dotY = scoreY + SCORE_FONT_SIZE - 8;
                renderer.drawText(".", dotX, dotY, 12, dotColor);
            }
        }
    }
} // namespace ui
