/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Ray.cpp
*/

#include "Ray.hpp"

namespace raytracer
{
    /**
     * @brief Constructs a Ray with the given origin and direction.
     * @param origin The origin point of the ray.
     * @param direction The direction vector of the ray.
     */
    Ray::Ray(const math::Point3D& origin, const math::Vector3D& direction)
        : origin(origin), direction(direction) {}

    /**
     * @brief Calculates the point along the ray at a given parameter t.
     *
     * Computes the position of a point on the ray using the formula:
     * P(t) = origin + t * direction.
     * @param t The parameter along the ray.
     * @return The point on the ray at parameter t.
     */
    math::Point3D Ray::pointAtParameter(float t) const
    {
        return origin + direction * t;
    }
}
