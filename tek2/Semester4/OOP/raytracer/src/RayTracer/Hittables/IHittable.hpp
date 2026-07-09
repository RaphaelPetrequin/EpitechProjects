/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** IHittable.hpp
*/

#pragma once

#include "Ray.hpp"
#include "HitRecord.hpp"
#include "AABB.hpp"

namespace raytracer
{
    /**
     * @class IHittable
     * @brief Represent an object able to being hit my a ray.
     */
    class IHittable
    {
        public:
            virtual ~IHittable() = default;

            virtual bool hit(const raytracer::Ray &ray, float tMin, float tMax, HitRecord &record) const = 0;
            virtual AABB getBoundingBox() const = 0;
            virtual math::Point3D centroid() const = 0;
    };
}
