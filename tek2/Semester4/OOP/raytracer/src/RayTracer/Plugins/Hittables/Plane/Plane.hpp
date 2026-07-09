/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Plane.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
#include "IHittable.hpp"
#include "AHittable.hpp"
#include "PlaneConfig.hpp"

namespace raytracer
{
    class Material;

    /**
     * @brief Represents a plane in 3D space, defined by a position and a normal vector.
     */
    class Plane : public AHittable
    {
        public:
            math::Point3D point;                ///< A point on the plane.
            math::Vector3D normal;              ///< The normal vector of the plane.
            std::shared_ptr<IMaterial> material; ///< The material of the plane.

            Plane(const PlaneConfig& config, std::shared_ptr<IMaterial> material);
            Plane(const std::unordered_map<std::string, std::string>& planeData, std::shared_ptr<IMaterial> material);
            bool hit(const raytracer::Ray &ray, float tMin, float tMax, HitRecord &record) const override;

        private:
            void buildPlane(const PlaneConfig &config, std::shared_ptr<IMaterial> material);
    };
}
