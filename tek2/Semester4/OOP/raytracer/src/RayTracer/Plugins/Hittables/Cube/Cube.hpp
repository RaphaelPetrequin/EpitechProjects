/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Cube.hpp
*/

#pragma once

#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
#include "IHittable.hpp"
#include "AHittable.hpp"
#include "CubeConfig.hpp"

namespace raytracer
{
    class Material;
    /**
     * @brief Represents a cube in 3D space, defined by a center and side length.
     */
    class Cube : public AHittable
    {
        public:
            math::Point3D center;               ///< The center of the cube.
            double side;                        ///< The length of one side of the cube.
            std::shared_ptr<IMaterial> material; ///< The material of the cube.

            Cube(const CubeConfig& config, std::shared_ptr<IMaterial> material);
            Cube(const std::unordered_map<std::string, std::string>& cubeData, std::shared_ptr<IMaterial> material);
            bool hit(const Ray &ray, float tMin, float tMax, HitRecord &record) const override;

        private:
            void buildCube(const CubeConfig &config, std::shared_ptr<IMaterial> material);
    };
}
