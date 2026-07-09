/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpatialGrid.hpp
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "game/component/IComponents.hpp"

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace engine
{
    /**
     * Spatial grid for optimized collision detection
     * Divides the screen into cells to reduce collision checks
     */
    class SpatialGrid
    {
      public:
        struct GridCell
        {
            std::vector<Entity> entities;

            void clear()
            {
                entities.clear();
            }

            void addEntity(Entity e)
            {
                entities.push_back(e);
            }
        };

        static constexpr int SCREEN_WIDTH  = 1920;
        static constexpr int SCREEN_HEIGHT = 1080;
        static constexpr int GRID_COLS     = 8; // 8x4 = 32 cellules
        static constexpr int GRID_ROWS     = 4;
        static constexpr int CELL_WIDTH    = SCREEN_WIDTH / GRID_COLS;  // 240px
        static constexpr int CELL_HEIGHT   = SCREEN_HEIGHT / GRID_ROWS; // 270px

        SpatialGrid()
            : grid(GRID_COLS * GRID_ROWS)
        { }

        /**
         * Clear all cells and rebuild the grid
         */
        void clear()
        {
            for (auto& cell : grid)
            {
                cell.clear();
            }
        }

        /**
         * Add an entity to the appropriate grid cell(s)
         */
        void addEntity(Entity entity, const game::component::Transform2D& pos, float width = 32.0f, float height = 32.0f)
        {
            int minCellX = std::max(0, static_cast<int>(pos.x - width / 2) / CELL_WIDTH);
            int maxCellX = std::min(GRID_COLS - 1, static_cast<int>(pos.x + width / 2) / CELL_WIDTH);
            int minCellY = std::max(0, static_cast<int>(pos.y - height / 2) / CELL_HEIGHT);
            int maxCellY = std::min(GRID_ROWS - 1, static_cast<int>(pos.y + height / 2) / CELL_HEIGHT);

            for (int x = minCellX; x <= maxCellX; ++x)
            {
                for (int y = minCellY; y <= maxCellY; ++y)
                {
                    int cellIndex = y * GRID_COLS + x;
                    grid[cellIndex].addEntity(entity);
                }
            }
        }

        /**
         * Remove an entity from its previous position
         */
        void removeEntity(Entity entity, const game::component::Transform2D& oldPos, float width = 32.0f, float height = 32.0f)
        {
            int minCellX = std::max(0, static_cast<int>(oldPos.x - width / 2) / CELL_WIDTH);
            int maxCellX = std::min(GRID_COLS - 1, static_cast<int>(oldPos.x + width / 2) / CELL_WIDTH);
            int minCellY = std::max(0, static_cast<int>(oldPos.y - height / 2) / CELL_HEIGHT);
            int maxCellY = std::min(GRID_ROWS - 1, static_cast<int>(oldPos.y + height / 2) / CELL_HEIGHT);

            for (int x = minCellX; x <= maxCellX; ++x)
            {
                for (int y = minCellY; y <= maxCellY; ++y)
                {
                    int   cellIndex = y * GRID_COLS + x;
                    auto& entities  = grid[cellIndex].entities;
                    entities.erase(std::remove(entities.begin(), entities.end(), entity), entities.end());
                }
            }
        }

        /**
         * Update entity position (remove from old, add to new)
         */
        void updateEntity(Entity                              entity,
                          const game::component::Transform2D& oldPos,
                          const game::component::Transform2D& newPos,
                          float width = 32.0f, float height = 32.0f)
        {
            removeEntity(entity, oldPos, width, height);
            addEntity(entity, newPos, width, height);
        }

        /**
         * Get entities in the same cells as the given position
         */
        std::vector<Entity> getEntitiesInRange(const game::component::Transform2D& pos, float width = 32.0f, float height = 32.0f)
        {
            std::unordered_set<Entity> uniqueEntities;

            int minCellX = std::max(0, static_cast<int>(pos.x - width / 2) / CELL_WIDTH);
            int maxCellX = std::min(GRID_COLS - 1, static_cast<int>(pos.x + width / 2) / CELL_WIDTH);
            int minCellY = std::max(0, static_cast<int>(pos.y - height / 2) / CELL_HEIGHT);
            int maxCellY = std::min(GRID_ROWS - 1, static_cast<int>(pos.y + height / 2) / CELL_HEIGHT);

            for (int x = minCellX; x <= maxCellX; ++x)
            {
                for (int y = minCellY; y <= maxCellY; ++y)
                {
                    int         cellIndex = y * GRID_COLS + x;
                    const auto& cell      = grid[cellIndex];
                    for (Entity entity : cell.entities)
                    {
                        uniqueEntities.insert(entity);
                    }
                }
            }

            return std::vector<Entity>(uniqueEntities.begin(), uniqueEntities.end());
        }

        /**
         * Get all entities in a specific cell
         */
        const std::vector<Entity>& getCell(int cellX, int cellY) const
        {
            int cellIndex = cellY * GRID_COLS + cellX;
            return grid[cellIndex].entities;
        }

        /**
         * Debug: Print grid statistics
         */
        void printStats() const
        {
            int totalEntities = 0;
            int occupiedCells = 0;

            for (const auto& cell : grid)
            {
                totalEntities += static_cast<int>(cell.entities.size());
                if (!cell.entities.empty())
                {
                    occupiedCells++;
                }
            }
        }

      private:
        std::vector<GridCell> grid;
    };

} // namespace engine