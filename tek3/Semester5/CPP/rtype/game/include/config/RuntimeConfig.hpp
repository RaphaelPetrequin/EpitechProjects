/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RuntimeConfig (header-only)
*/

#pragma once

#include <atomic>

namespace game::config
{
    class RuntimeConfig
    {
      public:
        static void setDifficulty(int value)
        {
            int clamped = value < 1 ? 1 : (value > 3 ? 3 : value);
            s_difficulty.store(clamped);
        }

        static int getDifficulty()
        {
            return s_difficulty.load();
        }

        // Helpers derived from difficulty
        // 1: easy, 2: normal, 3: hardcore
        static float getEnemySpawnIntervalSeconds()
        {
            switch (getDifficulty())
            {
                case 1: return 4.0f; // easy
                case 3: return 1.0f; // hardcore
                default: return 2.0f; // normal
            }
        }

        static int getPlayerLives()
        {
            switch (getDifficulty())
            {
                case 1: return 3; // easy
                case 3: return 1; // hardcore
                default: return 2; // normal
            }
        }

        static int getBossHP()
        {
            switch (getDifficulty())
            {
                case 1: return 10; // easy
                case 3: return 20; // hardcore
                default: return 15; // normal
            }
        }

      private:
        static inline std::atomic<int> s_difficulty{2}; // default normal
    };
} // namespace game::config


