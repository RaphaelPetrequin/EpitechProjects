/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SnakeMovementSystem
*/

#pragma once
#include "engine/ASystem.hpp"
#include "engine/Coordinator.hpp"
#include "snake/component/Components.hpp"
#include "snake/constant/SnakeCells.hpp"
#include "snake/constant/SnakeColors.hpp"

struct SnakeMovementSystem : public engine::ASystem<SnakeMovementSystem>
{
    engine::Coordinator* C;
    float                moveTimer     = 0.f;
    float                moveInterval  = 0.15f;
    std::size_t          pendingGrowth = 0;

    explicit SnakeMovementSystem(engine::Coordinator& ref)
        : C(&ref)
    { }

    void updateWithLog(float dt)
    {
        moveTimer += dt;
        if (moveTimer < moveInterval)
            return;
        moveTimer = 0.f;

        if (mEntities.empty())
            return;

        std::vector<snake::component::GridPosition> prevPositions;
        std::vector<engine::Entity>                 entitiesVec;
        for (auto entity : mEntities)
        {
            entitiesVec.push_back(entity);
            prevPositions.push_back(C->GetComponent<snake::component::GridPosition>(entity));
        }

        auto  it                  = mEntities.begin();
        auto& headGrid            = C->GetComponent<snake::component::GridPosition>(*it);
        auto& headMeta            = C->GetComponent<snake::component::SnakeMetadata>(*it);
        headMeta.currentDirection = headMeta.pendingDirection;

        switch (headMeta.currentDirection)
        {
            case snake::component::Direction::Up:
                --headGrid.y;
                break;
            case snake::component::Direction::Down:
                ++headGrid.y;
                break;
            case snake::component::Direction::Left:
                --headGrid.x;
                break;
            case snake::component::Direction::Right:
                ++headGrid.x;
                break;
        }

        size_t i = 1;
        for (++it; it != mEntities.end(); ++it, ++i)
        {
            C->GetComponent<snake::component::GridPosition>(*it) = prevPositions[i - 1];
        }

        for (auto entity : entitiesVec)
        {
            auto& grid = C->GetComponent<snake::component::GridPosition>(entity);
            auto& t    = C->GetComponent<game::component::Transform2D>(entity);
            t.x        = grid.x * snake::constant::SnakeCells::CELL_SIZE + snake::constant::SnakeCells::CELL_SIZE / 2.f;
            t.y        = grid.y * snake::constant::SnakeCells::CELL_SIZE + snake::constant::SnakeCells::CELL_SIZE / 2.f;
        }

        if (pendingGrowth > 0 && !prevPositions.empty())
        {
            auto  lastEntity = entitiesVec.back();
            auto& lastMeta   = C->GetComponent<snake::component::SnakeMetadata>(lastEntity);
            auto& lastGrid   = prevPositions.back();

            for (std::size_t g = 0; g < pendingGrowth; ++g)
            {
                auto newSeg = C->CreateEntity();
                C->AddComponent(newSeg, snake::component::GridPosition{lastGrid.x, lastGrid.y});
                C->AddComponent(newSeg, game::component::Sprite{snake::constant::SnakeCells::CELL_SIZE - 4,
                                                                snake::constant::SnakeCells::CELL_SIZE - 4,
                                                                snake::constant::SnakeColors::SNAKE_COLOR});
                C->AddComponent(newSeg, snake::component::SnakeMetadata{entitiesVec.size() + g, false, lastMeta.currentDirection, lastMeta.currentDirection});
                C->AddComponent(newSeg, game::component::Transform2D{lastGrid.x * snake::constant::SnakeCells::CELL_SIZE + snake::constant::SnakeCells::CELL_SIZE / 2.f,
                                                                     lastGrid.y * snake::constant::SnakeCells::CELL_SIZE + snake::constant::SnakeCells::CELL_SIZE / 2.f, 0.f});
            }

            pendingGrowth = 0;
        }
    }

    void addGrowth(std::size_t n)
    {
        pendingGrowth += n;
    }

    void resetState()
    {
        pendingGrowth = 0;
        moveTimer     = 0.f;
    }
};
