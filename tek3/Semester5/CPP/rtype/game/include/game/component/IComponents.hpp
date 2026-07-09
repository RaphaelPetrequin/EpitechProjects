/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IComponents.hpp
*/

#pragma once

#include "renderer/IRenderer.hpp"

#include <functional>
#include <string>

namespace game::component
{
    /**
     * Transform in 2D space (position + rotation)
     * x, y   position
     * rot    rotation in degrees
     */
    struct Transform2D
    {
        float x{0}, y{0}, rot{0};
    };

    /**
     * Velocity in 2D space
     * vx, vy velocity along X and Y axes
     */
    struct Velocity
    {
        float vx{0}, vy{0};
    };

    /**
     * Simple rectangle sprite (rendu)
     * w, h       width and height
     * rgba       color in RGBA8 format (0xRRGGBBAA)
     * ox, oy     origin (0..1) relative to DEST size (after scale)
     * scale      rendering scale
     */
    struct Sprite
    {
        float    w{24}, h{12};
        unsigned rgba{0xFFFFFFFFu};
        float    ox{0.5f}, oy{0.5f};
        float    scale{1.f};
    };

    /**
     * Sprite layer (rendering order)
     * lower layers are rendered first (in the back)
     */
    struct SpriteLayer
    {
        int layer = 0;

        SpriteLayer(int l = 0)
            : layer(l)
        { }
    };

    /**
     * Player tag (no data)
     * Used to identify the player entity
     */
    struct PlayerTag
    {
        int   id{-1};           // Player ID (for multiplayer)
        float speedMultiplier{1.f};
        float speedBoostTimer{0.f};
        bool  doubleShot{false};
        float doubleShotTimer{0.f};
    };

    /**
     * Enemy tag
     * damage     damage dealt to player on contact
     * cooldown   time between shots in seconds
     * speed      movement speed
     */
    struct EnemyTag
    {
        int   damage{1};
        float speed{100.f};
    };

    /**
     * Enemy bullet tag (no data)
     * Used to identify enemy bullet entities
     */
    struct BulletTag
    {
    };

    /**
     * Enemy bullet tag (no data)
     * Used to identify enemy bullet entities
     */
    struct EnemyBulletTag : BulletTag
    {
    };

    /**
     * Player bullet tag (no data)
     * Used to identify player bullet entities
     */
    struct PlayerBulletTag : BulletTag
    {
        enum Type
        {
            CHARGED_0 = 1,
            CHARGED_1 = 2,
            CHARGED_2 = 4,
            CHARGED_3 = 6
        };

        Type type{CHARGED_0};

        PlayerBulletTag(Type t = CHARGED_0)
            : type(t)
        { }
    };

    /**
     * Background tag (no data)
     * Used to identify background entities
     */
    struct BackgroundTag
    {
    };

    /**
     * SpriteSheet (rendu)
     * Contient les informations pour l'animation d'une feuille de sprites
     * tex        texture handle
     * imageW, imageH  width and height of a single frame
     * cols, rows      number of columns and rows in the spritesheet
     * frame      current frame index (0..cols*rows-1)
     * fps        animation speed (frames per second)
     * playing    whether the animation is playing
     * loop       whether the animation should loop
     * scale      rendering scale
     * ox, oy     origin (0..1) relative to DEST size (after scale
     */
    struct SpriteSheet
    {
        renderer::TextureHandle tex{};
        int                     imageW{0}, imageH{0};
        int                     cols{0}, rows{0};
        int                     frame{0};
        float                   fps{1.f};
        bool                    playing{true};
        bool                    loop{true};
        bool                    destroyOnEnd{false};
        float                   scale{1.f};
        float                   rotation{0.f};
        bool                    mirror{false};
        unsigned                rgba{0xFFFFFFFFu};
        int                     layer{0};
    };

    /**
     * SpriteConfig (declarative): where to read the sprite config from
     * cfgPath    path to the .cfg file (ex: "assets/sprites/player.cfg")
     * loaded     internal: prevents multiple reloads
     */
    struct SpriteConfig
    {
        std::string cfgPath;       // path to the .cfg file
        bool        loaded{false}; // internal: prevents multiple reloads
    };

    /**
     * TailoredMovement component
     * movementFunc   function defining the movement pattern
     * timeElapsed    time elapsed since the movement started
     * phase          phase offset for the movement
     * frequency      frequency of the movement
     * amplitude      amplitude of the movement
     * movementType   type of movement (0: sine wave, 1: cosine wave
     */
    struct TailoredMovement
    {
        std::function<void(float, float&, float&)> movementFunc;       // Function that takes the total time and the current position, returns the new Y position
        float                                      timeElapsed  = 0.f; // Time elapsed since the movement started
        float                                      phase        = 0.f;
        float                                      frequency    = 0.f;
        float                                      amplitude    = 0.f;
        int                                        movementType = 0; // 0: sine wave, 1: cosine wave
    };

    /**
     * Health component
     * currentHealth   current health points
     * maxHealth       maximum health points
     */
    struct Health
    {
        int currentHealth;
        int maxHealth;

        Health(int hp = 1)
            : currentHealth(hp), maxHealth(hp)
        { }

        bool isDead() const
        {
            return currentHealth <= 0;
        }

        void takeDamage(int damage = 1)
        {
            currentHealth = std::max(0, currentHealth - damage);
        }

        void heal(int amount)
        {
            currentHealth = std::min(maxHealth, currentHealth + amount);
        }
    };

    /**
     * Explosion component (no data)
     * Marks an entity as an explosion
     */
    struct ExplosionTag
    {
    };

    /**
     * Enemy type tags (no data)
     * Used to identify specific enemy types
     */
    struct EnemyBlitzcrankTag : EnemyTag
    {
    };

    /**
     * Enemy type tags (no data)
     * Used to identify specific enemy types
     */
    struct EnemyT6JediTag : EnemyTag
    {
    };

    /**
     * Enemy type tag for spinning robots (no data)
     * Used to identify spinning enemies
     */
    struct EnemySpinningTag : EnemyTag
    {
    };

    /**
     * Score component
     * currentScore         current score
     * scorePerSecondLoss   points lost per second (0 for now)
     * timeSinceLastLoss    timer for score loss
     */
    struct Score
    {
        int   currentScore;
        int   scorePerSecondLoss; // Points lost per second (0 by default)
        float timeSinceLastLoss;  // Timer tracking elapsed time since the last score loss

        Score(int initial = 0, int lossPerSecond = 0)
            : currentScore(initial), scorePerSecondLoss(lossPerSecond), timeSinceLastLoss(0.0f)
        { }

        void addScore(int points)
        {
            currentScore = std::max(0, currentScore + points);
        }

        void loseScore(int points)
        {
            currentScore = std::max(0, currentScore - points);
        }

        void setScore(int score)
        {
            currentScore = std::max(0, score);
        }
    };

    /**
     * ScoreValue component
     * points    points awarded when this entity is destroyed
     */
    struct ScoreValue
    {
        int points;

        ScoreValue(int p = 100)
            : points(p)
        { }
    };

    /**
     * Obstacle tag (no data)
     * Used to identify obstacle entities
     */
    struct ObstacleTag
    {
    };

    /**
     * Boss tag (no data)
     * Used to identify boss entities
     */
    struct BossTag
    {
    };

    /**
     * Aternos tag (no data)
     * Used to identify Aternos enemy entities
     */
    struct AternosTag
    {
    };

    /**
     * Power-up component attached to collectible entities
     * type        identifies the power-up category
     * value       magnitude (speed multiplier or  charges)
     * duration    effect length in seconds (if applicable)
     */
    struct PowerUp
    {
        enum class Type
        {
            SPEED_BOOST,
            DOUBLE_SHOT
        };

        Type  type{Type::SPEED_BOOST};
        float value{1.f};
        float duration{0.f};
    };
} // namespace game::component
