/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** Animation
*/

#include "Animation.hpp"

Animation::Animation(const std::vector<std::string>& frameFiles, float frameTime)
    : frameTime(frameTime)
{
    for (const auto& file : frameFiles)
    {
        Texture2D tex = LoadTexture(file.c_str());
        if (tex.id == 0) continue;
        frames.push_back(tex);
    }
    frameCount = frames.size();
}

Animation::~Animation()
{
    for (auto& tex : frames)
        if (tex.id > 0) UnloadTexture(tex);
}

void Animation::update(float delta)
{
    if (!active || finished) return;
    timer += delta;
    if (timer >= frameTime)
    {
        timer = 0.0f;
        currentFrame++;
        if (currentFrame >= frameCount)
        {
            currentFrame = frameCount - 1;
            finished = true;
            active = false;
        }
    }
}

void Animation::drawBillboard(const Camera& camera, float size)
{
    if (active && !frames.empty())
        DrawBillboard(camera, frames[currentFrame], {position.x, 0.5f, position.y}, size, WHITE);
}
