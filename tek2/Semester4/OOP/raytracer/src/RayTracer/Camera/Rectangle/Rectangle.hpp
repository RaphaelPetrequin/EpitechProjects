/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Rectangle3D.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace raytracer
{
    /**
     * @class Rectangle3D
     * @brief Represents a 3D parallelogram used to map 2D screen coordinates into 3D space.
     * This class defines a 3D rectangle using an origin point and two directional vectors:
     * one for the bottom side and one for the left side. These define a 2D coordinate space
     * within the rectangle, enabling mapping from (u, v) in [0, 1] to a point in 3D space.
     */
    class Rectangle3D
    {
        public:
            math::Point3D origin;       ///< Bottom-left corner of the rectangle
            math::Vector3D bottom_side; ///< Vector from origin to bottom-right corner
            math::Vector3D left_side;   ///< Vector from origin to top-left corner

            Rectangle3D();

            Rectangle3D(const math::Point3D& origin, const math::Vector3D& bottom_side, const math::Vector3D& left_side);

            math::Point3D pointAt(double u, double v) const;
    };
}
