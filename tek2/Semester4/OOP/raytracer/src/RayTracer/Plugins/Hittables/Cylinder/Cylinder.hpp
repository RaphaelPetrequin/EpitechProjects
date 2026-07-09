/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Cylinder.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
#include "IHittable.hpp"
#include "AHittable.hpp"
#include "CylinderConfig.hpp"

namespace raytracer
{
    class Material;

    /**
     * @brief Represents a vertical cylinder in 3D space.
     * Defined by a center point (on the axis), a radius, and optional height.
     */
    class Cylinder : public AHittable
    {
        public:
            math::Point3D center;               ///< Center point (on the axis).
            double radius;                      ///< Radius of the cylinder.
            double height;                      ///< Height of the cylinder (<= 0 means infinite).
            std::shared_ptr<IMaterial> material; ///< Material of the cylinder.

            Cylinder(const CylinderConfig& config, std::shared_ptr<IMaterial> material);
            Cylinder(const std::unordered_map<std::string, std::string>& cylinderData, std::shared_ptr<IMaterial> material);
            bool hit(const Ray &ray, float tMin, float tMax, HitRecord &record) const override;

        private:
            void buildCylinder(const CylinderConfig &config, std::shared_ptr<IMaterial> material);
    };
}
