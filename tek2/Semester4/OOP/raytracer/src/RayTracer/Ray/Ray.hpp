/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Ray.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace raytracer
{
    /**
     * @brief Represents a ray in 3D space, defined by an origin and a direction.
     */
    class Ray
    {
        public:
            math::Point3D origin;     ///< The origin point of the ray.
            math::Vector3D direction; ///< The direction vector of the ray.

            Ray() {
                origin = math::Point3D(0, 0, 0);
                direction = math::Vector3D(0, 0, 0);
            }
            Ray(const math::Point3D& origin, const math::Vector3D& direction);
            math::Point3D pointAtParameter(float t) const;
    };
}
