/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Assets.hpp
*/

#pragma once

#include "renderer/IRenderer.hpp"

#include <optional>
#include <string>

namespace engine
{
    /**
     * SpriteSheet configuration data loaded from a .cfg file
     * string image        path to the image file
     * int    imageW{0}    width of a single frame
     * int    imageH{0}    eight of a single frame
     * int    cols{0}      number of columns
     * int    rows{0}      number of rows
     * float  fps{0.f}     animation speed (frames per second)
     * float  scale{1.f}   rendering scale
     */
    struct SpriteSheetData
    {
        std::string image;               // path to the image file
        int         imageW{0};           // width of a single frame
        int         imageH{0};           // height of a single frame
        int         cols{0};             // number of columns
        int         rows{0};             // number of rows
        float       fps{0.f};            // animation speed (frames per second)
        float       scale{1.f};          // rendering scale
        float       rotation{0.f};       // rotation angle in degrees
        bool        loop{true};          // should the animation loop
        bool        destroyOnEnd{false}; // should the sprite be destroyed on animation end
        bool        stopped{false};      // is the animation stopped
        int         layer{0};            // rendering layer
        bool        mirror{false};       // should the sprite be mirrored
    };

    // Assets manager (textures, spritesheets, etc.)
    class Assets
    {
      public:
        static std::optional<SpriteSheetData> loadSpriteSheetCfg(const std::string& cfgPath);
        static renderer::TextureHandle        loadTexture(renderer::IRenderer& renderer, const std::string& path);
    };
} // namespace engine
