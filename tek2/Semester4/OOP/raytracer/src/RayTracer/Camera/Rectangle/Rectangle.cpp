/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Rectangle3D.cpp
*/

#include "Rectangle.hpp"

namespace raytracer
{
    Rectangle3D::Rectangle3D() = default;

     /**
     * @brief Constructs a Rectangle3D with given origin and sides
     * @param origin Bottom-left corner of the rectangle
     * @param bottom_side Vector to the bottom-right corner
     * @param left_side Vector to the top-left corner
     */
    Rectangle3D::Rectangle3D(const math::Point3D& origin, const math::Vector3D& bottom_side, const math::Vector3D& left_side)
        : origin(origin), bottom_side(bottom_side), left_side(left_side) {}

    /**
     * @brief Maps a (u, v) coordinate in [0, 1]x[0, 1] to a 3D point on the rectangle
     * @param u Horizontal coordinate (0 = left, 1 = right)
     * @param v Vertical coordinate (0 = bottom, 1 = top)
     * @return 3D point on the rectangle corresponding to the given (u, v)
     */
    math::Point3D Rectangle3D::pointAt(double u, double v) const
    {
        return origin + (bottom_side * u) + (left_side * v);
    }
}
