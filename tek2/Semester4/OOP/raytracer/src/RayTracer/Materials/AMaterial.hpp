/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** AMaterial.hpp
*/

#pragma once

#include "HitRecord.hpp"
#include "Vector3D.hpp"
#include "IMaterial.hpp"
#include "Ray.hpp"

namespace raytracer
{
    /**
     * @brief An interface for materials in the raytracer
     */
    class AMaterial : public IMaterial
    {
        public:
            /**
             * @brief Destroy the AMaterial object
             */
            virtual ~AMaterial() = default;

            virtual math::Vector3D emitted() const override { return math::Vector3D(0, 0, 0); }

            /**
             * @brief Scatter a ray off the material
             * @param in The incident ray
             * @param hit The hit record of the ray with the material
             * @param attenuation The attenuation of the scattered ray
             * @param scattered The scattered ray
             * @return true If the ray was scattered
             * @return false Otherwise
             */
            virtual bool scatter(const Ray &in, const HitRecord &hit, math::Vector3D &attenuation, Ray &scattered, uint &state) const override = 0;

            virtual std::shared_ptr<IMaterial> clone() const override = 0;
            virtual std::shared_ptr<IMaterial> cloneWithNewColor(math::Point3D) const override = 0;
    };
}