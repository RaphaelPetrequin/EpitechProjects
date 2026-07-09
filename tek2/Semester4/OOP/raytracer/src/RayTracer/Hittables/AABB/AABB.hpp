/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** AABB
*/

#pragma once

#include "Point3D.hpp"
#include "Ray.hpp"

namespace raytracer
{
    class Ray;
    class HitRecord;

    /**
     * @class AABB
     * @brief Axis-Aligned Bounding Box (AABB) class for 3D space.
     */
    class AABB
    {
        public:
            AABB() : min(0, 0, 0), max(0, 0, 0) {}
            AABB(math::Point3D min, math::Point3D max);
            math::Point3D min; ///< Minimum point of the bounding box
            math::Point3D max; ///< Maximum point of the bounding box

            AABB merge(const AABB& other) const;
            bool intersect(const Ray& ray, float tMin, float tMax)const;
    };
}