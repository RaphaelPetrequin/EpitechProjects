/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Cone.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
#include "IHittable.hpp"
#include "AHittable.hpp"
#include "ConeConfig.hpp"

namespace raytracer
{
    class Material;

    /**
     * @brief Represents a cone in 3D space, defined by a position, height, and radius.
     */
    class Cone : public AHittable
    {
        public:
            math::Point3D center;             ///< The position of the cone's base.
            double height;                      ///< The height of the cone.
            double radius;                      ///< The radius of the cone's base.
            std::shared_ptr<IMaterial> material; ///< The material of the cone.

            Cone(const ConeConfig& config, std::shared_ptr<IMaterial> material);
            Cone(const std::unordered_map<std::string, std::string>& coneData, std::shared_ptr<IMaterial> material);
            bool hit(const Ray &ray, float tMin, float tMax, HitRecord &record) const override;

        private:
            void buildCone(const ConeConfig &config, std::shared_ptr<IMaterial> material);
    };
}
