/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** AABB
*/

#include "AABB.hpp"

namespace raytracer
{
    /**
     * @brief Construct a new AABB object
     * @param min The minimum point of the bounding box
     * @param max The maximum point of the bounding box
     */
    AABB::AABB(math::Point3D min, math::Point3D max)
        : min(min), max(max) {}

    /**
     * @brief Check if a ray intersects with the AABB.
     * @param ray The ray to check for intersection.
     * @return true if the ray intersects with the AABB, false otherwise.
     */
    bool AABB::intersect(const Ray& ray, float tMin, float tMax) const
    {
        for (int axis = 0; axis < 3; axis++) {
            float invD = 1.0f / ray.direction[axis];
            float t0 = (min[axis] - ray.origin[axis]) * invD;
            float t1 = (max[axis] - ray.origin[axis]) * invD;
    
            if (invD < 0.0f)
                std::swap(t0, t1);
    
            tMin = std::max(t0, tMin);
            tMax = std::min(t1, tMax);
    
            if (tMax < tMin)
                return false;
        }
        return true;
    }

    /**
     * @brief Merge this AABB with another AABB.
     * @param other The other AABB to merge with.
     * @return A new AABB that encompasses both this and the other AABB.
     */
    AABB AABB::merge(const AABB& other) const
    {
        return AABB(
            min.min(other.min),
            max.max(other.max)
        );
    }
}