/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Clock
*/

#pragma once

#include <unordered_map>

namespace game::core
{

    /**
     * Clock class: manages elapsed time and entity animation timing
     * update(dt)               update the clock with delta time
     * pause()                  pause the clock
     * resume()                 resume the clock
     * reset()                  reset the clock to zero
     * getTime()                get the total elapsed time
     * canUpdate(entityId, fps) check if an entity's animation can be updated based on its fps
     */
    class Clock
    {
      private:
        float elapsed; // total elapsed time in seconds
        bool  paused;  // is the clock paused

        std::unordered_map<int, float> entityAnimationLastUpdate; // entityId -> last update time

      public:
        Clock()
            : elapsed(0.0f), paused(false)
        { }

        ~Clock() = default;

        /** Update the clock
         * @param dt Delta time in seconds
         */
        void update(float dt)
        {
            if (!paused)
                elapsed += dt;
        }

        // Pause the clock
        void pause()
        {
            paused = true;
        }

        // Resume the clock
        void resume()
        {
            paused = false;
        }

        // Reset the clock
        void reset()
        {
            elapsed = 0.0f;
        }

        // Get the elapsed time
        float getTime() const
        {
            return elapsed;
        }

        /**
         * Check if an entity's animation can be updated based on its fps
         * @param entityId ID of the entity
         * @param fps Frames per second for the entity's animation
         * @return true if the animation can be updated, false otherwise
         */
        bool canUpdate(int entityId, float fps)
        {
            float currentTime = getTime();
            if (fps <= 0)
                return false;

            float interval = 1.0f / fps;
            if (entityAnimationLastUpdate.find(entityId) == entityAnimationLastUpdate.end())
            {
                entityAnimationLastUpdate[entityId] = currentTime;
                return true;
            }
            else
            {
                float lastUpdateTime = entityAnimationLastUpdate[entityId];
                if (currentTime - lastUpdateTime >= interval)
                {
                    entityAnimationLastUpdate[entityId] = currentTime;
                    return true;
                }
            }
            return false;
        }
    };

} // namespace game::core