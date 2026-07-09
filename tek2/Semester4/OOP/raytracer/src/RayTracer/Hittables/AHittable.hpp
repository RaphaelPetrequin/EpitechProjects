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
#include "IHittable.hpp"
#include "AHittable.hpp"

namespace raytracer
{
    class AHittable : public IHittable
    {
        public:
            virtual ~AHittable() = default;
            virtual bool hit(const raytracer::Ray &ray, float tMin, float tMax, HitRecord &record) const override = 0;
            virtual AABB getBoundingBox() const override {
                return AABB(math::Point3D(0, 0, 0), math::Point3D(0, 0, 0));
            }
            virtual math::Point3D centroid() const override {
                return math::Point3D(0, 0, 0);
            }
    };
}
