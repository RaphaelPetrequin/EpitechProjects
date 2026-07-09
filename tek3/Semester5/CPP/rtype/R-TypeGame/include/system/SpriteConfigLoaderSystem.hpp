/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpriteConfigSystem
*/

#pragma once

#include "engine/ASystem.hpp"
#include "engine/Assets.hpp"
#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"

#include <iostream>

/**
 * SpriteConfig loader system: loads SpriteSheet from SpriteConfig
 */
struct SpriteConfigLoaderSystem : public engine::ASystem<SpriteConfigLoaderSystem>
{
    engine::Coordinator* C; // Reference to the coordinator
    renderer::IRenderer* R; // Reference to the renderer

    std::unordered_map<std::string, game::component::SpriteSheet> cache; // Cache loaded SpriteSheets

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     * @param renderer Reference to the renderer
     */
    explicit SpriteConfigLoaderSystem(engine::Coordinator& ref, renderer::IRenderer& renderer)
        : C(&ref), R(&renderer)
    {
    }

    /**
     * Update implementation: loads SpriteSheets for entities with SpriteConfig
     */
    void updateImpl()
    {
        for (auto e : mEntities)
        {
            auto& sc = C->GetComponent<game::component::SpriteConfig>(e);
            if (sc.loaded || sc.cfgPath.empty())
            {
                continue;
            }

            game::component::SpriteSheet sheet{};
            int                          layerValue = 0;
            // Check cache first
            if (cache.find(sc.cfgPath) != cache.end())
            {
                sheet      = cache[sc.cfgPath];
                layerValue = sheet.layer;
            }
            else
            {
                auto dataOpt = engine::Assets::loadSpriteSheetCfg(sc.cfgPath);
                if (!dataOpt.has_value())
                {
                    sc.loaded = true;
                    continue;
                }
                const auto& d = *dataOpt;

                renderer::TextureHandle tex = engine::Assets::loadTexture(*R, d.image);
                if (tex.id < 0)
                {
                    sc.loaded = true;
                    continue;
                }
                // Install/overwrite SpriteSheet
                sheet.tex          = tex;
                sheet.imageW       = d.imageW;
                sheet.imageH       = d.imageH;
                sheet.cols         = d.cols;
                sheet.rows         = d.rows;
                sheet.fps          = d.fps >= 0.f ? d.fps : 10.f;
                sheet.scale        = d.scale;
                sheet.loop         = d.loop;
                sheet.destroyOnEnd = d.destroyOnEnd;
                sheet.playing      = !d.stopped;
                sheet.layer        = d.layer;
                layerValue         = d.layer;
                sheet.rotation     = d.rotation;
                sheet.mirror       = d.mirror;
                cache[sc.cfgPath]  = sheet;
            }
            if (C->HasComponent<game::component::SpriteSheet>(e))
            {
                C->GetComponent<game::component::SpriteSheet>(e) = sheet;
            }
            else
            {
                C->AddComponent(e, sheet);
            }

            if (C->HasComponent<game::component::Sprite>(e))
            {
                C->RemoveComponent<game::component::Sprite>(e);
            }

            if (C->HasComponent<game::component::SpriteLayer>(e))
            {
                C->GetComponent<game::component::SpriteLayer>(e).layer = sheet.layer;
            }
            else
            {
                C->AddComponent(e, game::component::SpriteLayer(sheet.layer));
            }

            sc.loaded = true;
        }
    }
};