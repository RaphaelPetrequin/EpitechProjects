/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RenderPass.hpp
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"
#include "renderer/IRenderer.hpp"

#include <algorithm>
#include <map>
#include <set>

namespace game::core
{

    /**
     * 2D render pass: draws all entities with Transform2D + (Sprite or SpriteSheet)
     */
    struct RenderPass2D
    {
        engine::Coordinator* C;

        /**
         * Constructor
         * @param ref Reference to the engine coordinator
         */
        explicit RenderPass2D(engine::Coordinator& ref)
            : C(&ref)
        {
        }

        /**
         * Draw all entities in the given set
         * @param R Reference to the renderer
         * @param ents Set of entities to draw
         */
        void drawSprites(renderer::IRenderer& R, const std::set<engine::Entity>& ents)
        {
            struct RenderEntry
            {
                engine::Entity entity;
                bool           isSpriteSheet{false};
            };

            std::map<int, std::vector<RenderEntry>> layeredOrderedEntities;

            for (auto e : ents)
            {
                if (!C->HasComponent<component::Transform2D>(e))
                {
                    continue;
                }

                int layerValue = 0;
                if (C->HasComponent<component::SpriteLayer>(e))
                {
                    layerValue = C->GetComponent<component::SpriteLayer>(e).layer;
                }

                if (C->HasComponent<component::SpriteSheet>(e))
                {
                    if (C->HasComponent<component::BackgroundTag>(e))
                    {
                        auto&           pos = C->GetComponent<component::Transform2D>(e);
                        auto&           bg  = C->GetComponent<component::SpriteSheet>(e);
                        renderer::RectI src{bg.frame, 0, bg.imageW, bg.imageH};

                        R.drawSprite(bg.tex, src, pos.x, pos.y, pos.rot, bg.scale, bg.rgba);
                        continue;
                    }

                    layeredOrderedEntities[layerValue].push_back(RenderEntry{e, true});
                    continue;
                }

                if (C->HasComponent<component::Sprite>(e))
                {
                    layeredOrderedEntities[layerValue].push_back(RenderEntry{e, false});
                    continue;
                }
            }

            for (const auto& [layer, entities] : layeredOrderedEntities)
            {
                for (const auto& entry : entities)
                {
                    if (entry.isSpriteSheet)
                    {
                        auto& pos                = C->GetComponent<component::Transform2D>(entry.entity);
                        auto& sh                 = C->GetComponent<component::SpriteSheet>(entry.entity);
                        int   currentCol         = sh.frame % sh.cols;
                        int   currentRow         = sh.frame / sh.cols;
                        int   xSize              = sh.imageW / sh.cols;
                        int   ySize              = sh.imageH / sh.rows;
                        int   xSpriteSheetOffset = (xSize) *currentCol;
                        int   ySpriteSheetOffset = (ySize) *currentRow;

                        float           posX = pos.x;
                        renderer::RectI src{xSpriteSheetOffset, ySpriteSheetOffset, xSize, ySize};
                        if (sh.mirror)
                        {
                            src.x = xSpriteSheetOffset + xSize;
                            src.w = -xSize;
                            posX -= xSize * sh.scale;
                        }

                        R.drawSprite(sh.tex, src, posX, pos.y, pos.rot, sh.scale, sh.rgba);
                    }
                    else
                    {
                        auto& pos = C->GetComponent<component::Transform2D>(entry.entity);
                        auto& sp  = C->GetComponent<component::Sprite>(entry.entity);
                        R.drawRect(pos.x, pos.y, pos.rot, sp.w, sp.h, sp.scale, sp.rgba);
                    }
                }
            }
        }
    };

} // namespace game::core
