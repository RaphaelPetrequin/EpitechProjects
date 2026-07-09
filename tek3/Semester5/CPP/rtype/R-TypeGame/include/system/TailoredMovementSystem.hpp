#pragma once

#include "engine/Coordinator.hpp"
#include "engine/ISystem.hpp"
#include "game/component/IComponents.hpp"
#include "system/ExplosionSystem.hpp"

#include <cmath>
#include <functional>
#include <vector>

struct TailoredMovementSystem : public engine::ASystem<TailoredMovementSystem>
{
    engine::Coordinator*   C; // Reference to the coordinator
    static constexpr float SPINNING_SPLINE_END_TIME = 2.0f;

    /**
     * Constructor
     * @param ref Reference to the engine coordinator
     */
    explicit TailoredMovementSystem(engine::Coordinator& ref)
        : C(&ref)
    { }

    /**
     * Update implementation: updates Transform2D based on TailoredMovement
     * @param dt Delta time since last update
     */
    void updateImpl(float dt)
    {
        std::vector<engine::Entity> spinningToExplode;
        spinningToExplode.reserve(4);

        for (auto e : mEntities)
        {
            auto& tailored  = C->GetComponent<game::component::TailoredMovement>(e);
            auto& transform = C->GetComponent<game::component::Transform2D>(e);

            tailored.timeElapsed += dt;

            tailored.movementFunc(tailored.timeElapsed, transform.x, transform.y);

            if (C->HasComponent<game::component::EnemySpinningTag>(e) && tailored.timeElapsed >= SPINNING_SPLINE_END_TIME)
            {
                spinningToExplode.push_back(e);
            }
        }

        for (auto entity : spinningToExplode)
        {
            if (!C->HasComponent<game::component::Transform2D>(entity))
            {
                continue;
            }

            auto transform = C->GetComponent<game::component::Transform2D>(entity);
            ExplosionSystem::createExplosion(C, transform.x, transform.y, ExplosionSystem::EntityType::ENEMY);
            C->DestroyEntity(entity);
        }
    }
};
