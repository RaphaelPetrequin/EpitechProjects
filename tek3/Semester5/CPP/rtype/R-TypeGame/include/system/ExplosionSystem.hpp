/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ExplosionSystem
*/

#pragma once

#include "engine/Coordinator.hpp"
#include "game/audio/Audio.hpp"
#include "game/component/IComponents.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

/**
 * ExplosionSystem: handles creation of explosion effects
 */
class ExplosionSystem
{
  public:
    enum class EntityType
    {
        PLAYER,
        ENEMY,
        BULLET,
        BOSS
    };

    /**
     * Create an explosion effect at the given position
     * @param coordinator Reference to the coordinator
     * @param x X position of the explosion
     * @param y Y position of the explosion
     * @param type Type of entity that caused the explosion
     */
    static void createExplosion(engine::Coordinator* coordinator, float x, float y, EntityType type = EntityType::ENEMY)
    {
        // Play explosion sound for all explosion types
        game::audio::playExplosion();

        if (type == EntityType::PLAYER || type == EntityType::ENEMY || type == EntityType::BOSS)
        {
            createEntityExplosion(coordinator, x, y);
        }
        else if (type == EntityType::BULLET)
        {
            createBulletExplosion(coordinator, x, y);
        }
    }

  private:
    /**
     * Create explosion for entities (player, enemy, boss)
     */
    static void createEntityExplosion(engine::Coordinator* coordinator, float x, float y)
    {
        int explosionType = std::rand() % 3 + 1; // Random explosion type between 1 and 3
        int rotation      = std::rand() % 360;   // Random rotation angle

        engine::Entity explosion = coordinator->CreateEntity();

        coordinator->AddComponent(explosion, game::component::Transform2D{x, y, static_cast<float>(rotation)});
        coordinator->AddComponent(explosion, game::component::SpriteConfig{"assets/sprites/explosions/explosion" + std::to_string(explosionType) + "/spritesheet.cfg"});
        coordinator->AddComponent(explosion, game::component::ExplosionTag{});

        std::cout << "Entity explosion created at (" << x << ", " << y << ")" << std::endl;
    }

    /**
     * Create explosion for bullets
     */
    static void createBulletExplosion(engine::Coordinator* coordinator, float x, float y)
    {
        int rotation = std::rand() % 360; // Random rotation angle

        engine::Entity explosion = coordinator->CreateEntity();

        coordinator->AddComponent(explosion, game::component::Transform2D{x, y, static_cast<float>(rotation)});
        coordinator->AddComponent(explosion, game::component::SpriteConfig{"assets/sprites/explosions/bullet_explosion/bullet_explosion.cfg"});
        coordinator->AddComponent(explosion, game::component::ExplosionTag{});

        std::cout << "Bullet explosion created at (" << x << ", " << y << ")" << std::endl;
    }
};