/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** HitRecord.hpp
*/

#pragma once

#include "Ray.hpp"
#include <memory>

namespace raytracer
{
    class IMaterial;
    /**
     * @class HitRecord
     * @brief Class representing a record of a hit
     */
    class HitRecord
    {
        public:
            math::Point3D point;                ///< Point of the hit
            math::Vector3D normal;              ///< Normal at the hit point
            double t;                           ///< Parameter at which the hit occurs
            std::shared_ptr<IMaterial> material; ///< Material of the hittable

            /**
             * @brief Construct a new HitRecord object
             */
            HitRecord() = default;

            /**
             * @brief Construct a new HitRecord object
             * @param p Point of the hit
             * @param n Normal at the hit point
             * @param t Parameter at which the hit occurs
             */
            HitRecord(const math::Point3D &p, const math::Vector3D &n, double t)
                : point(p), normal(n), t(t) {}

            /**
             * @brief Destroy the HitRecord object
             */
            ~HitRecord() = default;

            /**
             * @brief Copy constructor
             * @param rec HitRecord to copy
             */
            HitRecord(const HitRecord &record) = default;

            /**
             * @brief Move constructor
             * @param rec HitRecord to move
             */
            HitRecord(HitRecord &&record) = default;

            /**
             * @brief Copy assignment operator
             * @param rec HitRecord to copy
             * @return HitRecord& Reference to the copied HitRecord
             */
            HitRecord &operator=(const HitRecord &record) = default;

            /**
             * @brief Move assignment operator
             * @param rec HitRecord to move
             * @return HitRecord& Reference to the moved HitRecord
             */
            HitRecord &operator=(HitRecord &&record) = default;
    };
}
