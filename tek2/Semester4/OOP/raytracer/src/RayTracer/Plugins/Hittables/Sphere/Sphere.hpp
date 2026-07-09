/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Sphere.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
#include "IHittable.hpp"
#include "AHittable.hpp"
#include "SphereConfig.hpp"

namespace raytracer
{
    class Material;
    /**
     * @brief Represents a sphere in 3D space, defined by a center and a radius.
     */
    class Sphere : public AHittable
    {
        public:
            math::Point3D center;               ///< The center of the sphere.
            double radius;                      ///< The radius of the sphere.
            std::shared_ptr<IMaterial> material; ///< The material    of the sphere.

            Sphere(const SphereConfig& config, std::shared_ptr<IMaterial> material);
            Sphere(const std::unordered_map<std::string, std::string>& sphereData, std::shared_ptr<IMaterial> material);
            bool hit(const raytracer::Ray &ray, float tMin, float tMax, HitRecord &record) const override;
        private:
            void buildSphere(const SphereConfig &config, std::shared_ptr<IMaterial> material);
    };
}
