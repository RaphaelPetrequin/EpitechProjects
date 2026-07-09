/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Triangle.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
#include "IHittable.hpp"
#include "AHittable.hpp"
#include "TriangleConfig.hpp"

namespace raytracer
{
    class Material;

    /**
     * @brief Represents a single triangle defined by three vertices.
     */
    class Triangle : public AHittable
    {
        public:
            math::Point3D v0, v1, v2;           ///< Triangle vertices
            std::shared_ptr<IMaterial> material; ///< Triangle material

            Triangle(const TriangleConfig &config, std::shared_ptr<IMaterial> material);
            Triangle(const std::unordered_map<std::string, std::string> &triangleData, std::shared_ptr<IMaterial> material);
            bool hit(const Ray &ray, float tMin, float tMax, HitRecord &record) const override;
            AABB getBoundingBox() const override;
            math::Point3D centroid() const override
            {
                return math::Point3D(
                    (v0.x() + v1.x() + v2.x()) / 3,
                    (v0.y() + v1.y() + v2.y()) / 3,
                    (v0.z() + v1.z() + v2.z()) / 3
                );
            }
        private:
            void buildTriangle(const TriangleConfig &config, std::shared_ptr<IMaterial> material);
    };
}
