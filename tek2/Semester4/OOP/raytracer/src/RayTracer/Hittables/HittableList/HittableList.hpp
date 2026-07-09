/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** HittableList.hpp
*/

#pragma once

#include <vector>
#include <memory>
#include "IHittable.hpp"
#include "AHittable.hpp"
#include "HitRecord.hpp"

namespace raytracer
{
    /**
     * @class HittableList
     * @brief Class representing a list of hittable objects.
     */
    class HittableList : public AHittable
    {
        public:
            std::vector<std::shared_ptr<IHittable>> objects; ///< List of objects

            HittableList();
            HittableList(std::shared_ptr<IHittable> object);

            bool empty() const;
            size_t size() const;
            void clear();
            void add(std::shared_ptr<IHittable> object);
            math::Point3D centroid() const override;
            AABB getBoundingBox() const override;
            bool hit(const Ray &ray, float tMin, float tMax, HitRecord &record) const override;
    };
}
