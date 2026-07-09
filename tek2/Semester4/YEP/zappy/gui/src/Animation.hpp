/*
** EPITECH PROJECT, 2025
** zappy
** File description:
** Animation
*/

#pragma once
#include "raylib.h"
#include <vector>
#include <string>

class Animation
{
    public:
        Animation(const std::vector<std::string>& frameFiles, float frameTime);
        ~Animation();

        void start(Vector2 pos) { position = pos; timer = 0.0f; currentFrame = 0; finished = false; active = true; }
        void update(float delta);
        void drawBillboard(const Camera& camera, float size);
        bool isActive() const { return active; }
        void stop() { active = false; }

    private:
        std::vector<Texture2D> frames;
        float frameTime;
        float timer = 0.0f;
        int currentFrame = 0;
        int frameCount = 0;
        bool finished = false;
        bool active = false;
        Vector2 position = {0, 0};
};
