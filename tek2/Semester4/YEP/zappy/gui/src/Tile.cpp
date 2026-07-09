/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Tile.cpp
*/

#include "Tile.hpp"
#include "Types.hpp"

#define STONE_OFFSET 0.2f
#define PIG_OFFSET 0.2f

/**
 * @brief Constructor for the Tile class.
 * @param x The X coordinate of the tile.
 * @param y The Y Coordinate of the tile.
 */
Tile::Tile(int x, int y)
    : x(x), y(y)
{
    float tileSize = 0.4f;
    float baseX = static_cast<float>(x) * (5 * tileSize);
    float baseZ = static_cast<float>(y) * (5 * tileSize);

    float minY = 0.0f;
    float maxY = 2.0f;

    const float tileOffset = 0.2f;
    boundingBox.min = { baseX - tileOffset, minY, baseZ - tileOffset };
    boundingBox.max = { baseX + (5 * tileSize) - tileOffset, maxY, baseZ + (5 * tileSize) - tileOffset};
}

/**
 * @brief Displays the tile's resources.
 * This function is currently a placeholder and does not implement any display logic.
 */
void Tile::display(std::vector<Model> models) const
{
    float tileSize = 0.4f;
    float baseX = static_cast<float>(x) * (5 * tileSize);
    float baseY = 0.0f;
    float baseZ = static_cast<float>(y) * (5 * tileSize);

    for (int dz = 0; dz < 5; ++dz)
    {
        for (int dx = 0; dx < 5; ++dx)
        {
            bool isStone = (dx == 0 && dz == 4) || (dx == 4 && dz == 0) || (dx == 4 && dz == 4);

            Vector3 pos = {baseX + dx * tileSize, baseY, baseZ + dz * tileSize};

            DrawModel(models[GRASS], pos, 0.2f, WHITE);

            if (isStone)
            {
                pos = {(baseX + dx * tileSize) - STONE_OFFSET, 0.4f, (baseZ + dz * tileSize) - STONE_OFFSET};

                DrawModel(models[STONE], pos, 0.4f, WHITE);
            }

            if (dx == 0 && dz == 0)
            {
                for (int i = 0; i < resources[0]; ++i)
                {
                    Vector3 coalPos = {pos.x, pos.y + (i * 0.4f) + 0.60f, pos.z + PIG_OFFSET}; // 0.25f is the vertical offset between coals
                    DrawModel(models[PIG], coalPos, 0.03f, WHITE);
                }
            }

            if (dx == 0 && dz == 3)
            {
                for (int i = 0; i < resources[1]; ++i)
                {
                    Vector3 coalPos = {pos.x - STONE_OFFSET, pos.y + (i * 0.4f) + 0.4f, pos.z - STONE_OFFSET}; // 0.25f is the vertical offset between coals
                    DrawModel(models[COAL], coalPos, 0.4f, WHITE);
                }
            }

            if (dx == 1 && dz == 4)
            {
                for (int i = 0; i < resources[2]; ++i)
                {
                    Vector3 coalPos = {pos.x - STONE_OFFSET, pos.y + (i * 0.4f) + 0.4f, pos.z - STONE_OFFSET}; // 0.25f is the vertical offset between coals
                    DrawModel(models[IRON], coalPos, 0.4f, WHITE);
                }
            }

            if (dx == 3 && dz == 4)
            {
                for (int i = 0; i < resources[3]; ++i)
                {
                    Vector3 coalPos = {pos.x - STONE_OFFSET, pos.y + (i * 0.4f) + 0.4f, pos.z - STONE_OFFSET}; // 0.25f is the vertical offset between coals
                    DrawModel(models[REDSTONE], coalPos, 0.4f, WHITE);
                }
            }

            if (dx == 4 && dz == 3)
            {
                for (int i = 0; i < resources[4]; ++i)
                {
                    Vector3 coalPos = {pos.x - STONE_OFFSET, pos.y + (i * 0.4f) + 0.4f, pos.z - STONE_OFFSET}; // 0.25f is the vertical offset between coals
                    DrawModel(models[LAPIS], coalPos, 0.4f, WHITE);
                }
            }

            if (dx == 4 && dz == 1)
            {
                for (int i = 0; i < resources[5]; ++i)
                {
                    Vector3 coalPos = {pos.x - STONE_OFFSET, pos.y + (i * 0.4f) + 0.4f, pos.z - STONE_OFFSET}; // 0.25f is the vertical offset between coals
                    DrawModel(models[EMERALD], coalPos, 0.4f, WHITE);
                }
            }

            if (dx == 3 && dz == 0)
            {
                for (int i = 0; i < resources[6]; ++i)
                {
                    Vector3 coalPos = {pos.x - STONE_OFFSET, pos.y + (i * 0.4f) + 0.4f, pos.z - STONE_OFFSET}; // 0.25f is the vertical offset between coals
                    DrawModel(models[DIAMOND], coalPos, 0.4f, WHITE);
                }
            }
        }
    }
}

/**
 * @brief Updates the resources of the tile.
 * @param q0 New quantity of resource 0 (pig -> food).
 * @param q1 New quantity of resource 1 (coal -> linemate).
 * @param q2 New quantity of resource 2 (iron -> deraumere).
 * @param q3 New quantity of resource 3 (redstone -> sibur).
 * @param q4 New quantity of resource 4 (lapis -> mendiane).
 * @param q5 New quantity of resource 5 (emerald -> phiras).
 * @param q6 New quantity of resource 6 (diamond -> thystame).
 */
void Tile::updateResources(int q0, int q1, int q2, int q3, int q4, int q5, int q6)
{
    resources[0] = q0;
    resources[1] = q1;
    resources[2] = q2;
    resources[3] = q3;
    resources[4] = q4;
    resources[5] = q5;
    resources[6] = q6;
}