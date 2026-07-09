/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SnakeCollisionSystem
*/

#pragma once
#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "snake/component/Components.hpp"
#include "snake/constant/SnakeCells.hpp"

struct SnakeCollisionSystem : public engine::ASystem<SnakeCollisionSystem>
{
    engine::Coordinator* C;
    bool                 foodEatenFlag     = false;
    bool                 wallCollisionFlag = false;
    bool                 selfCollisionFlag = false;

    explicit SnakeCollisionSystem(engine::Coordinator& ref)
        : C(&ref)
    { }

    void updateWithLog(float /*dt*/)
    {
        foodEatenFlag     = false;
        wallCollisionFlag = false;
        selfCollisionFlag = false;

        if (mEntities.empty())
            return;

        auto  headEntity = *mEntities.begin();
        auto& headGrid   = C->GetComponent<snake::component::GridPosition>(headEntity);

        // Wall collision
        if (headGrid.x < 0 || headGrid.x >= snake::constant::SnakeCells::GRID_WIDTH ||
            headGrid.y < 0 || headGrid.y >= snake::constant::SnakeCells::GRID_HEIGHT)
        {
            wallCollisionFlag = true;
        }

        // Self collision
        auto it = std::next(mEntities.begin());
        for (; it != mEntities.end(); ++it)
        {
            auto& segGrid = C->GetComponent<snake::component::GridPosition>(*it);
            if (segGrid.x == headGrid.x && segGrid.y == headGrid.y)
            {
                selfCollisionFlag = true;
            }
        }

        // Food collision
        for (auto entity : C->GetEntitiesWithComponent<snake::component::FoodTag>())
        {
            auto& foodGrid = C->GetComponent<snake::component::GridPosition>(entity);
            if (foodGrid.x == headGrid.x && foodGrid.y == headGrid.y)
            {
                foodEatenFlag = true;
            }
        }
    }

    bool foodEaten() const
    {
        return foodEatenFlag;
    }

    bool wallCollision() const
    {
        return wallCollisionFlag;
    }

    bool selfCollision() const
    {
        return selfCollisionFlag;
    }
};
