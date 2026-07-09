/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Cube.cpp
*/

#include "Cube.hpp"
#include "RegisterPluginMacro.hpp"
#include <algorithm>

namespace raytracer
{
    REGISTER_HITTABLE(Cube)

    /**
     * @brief Construct a new Cube object
     * @param config The configuration for the cube (CubeConfig)
     */
    Cube::Cube(const CubeConfig& config, std::shared_ptr<IMaterial> material)
    {
        buildCube(config, material);
    }

    /**
     * @brief Construct a new Cube object from a map of parameters
     * @param cubeData The map containing the cube parameters
     */
    Cube::Cube(const std::unordered_map<std::string, std::string>& cubeData, std::shared_ptr<IMaterial> material)
    {
        buildCube(CubeConfig::fromMap(cubeData), material);
    }

    /**
     * @brief Build the cube using the provided configuration
     * @param config The configuration for the cube (CubeConfig)
     */
    void Cube::buildCube(const CubeConfig &config, std::shared_ptr<IMaterial> material)
    {
        center = config.position;
        side = config.size;
        this->material = material;
    }

    /**
     * @brief Check whether the ray intersects the cube (AABB approach)
     * This implementation uses the slab method for axis-aligned bounding boxes.
     * It checks intersection with the cube's bounding box defined by min/max corners.
     * @param ray A ray with origin and direction
     * @param rec A HitRecord class
     * @return true If the ray intersects with the cube
     * @return false Otherwise
     */
    bool Cube::hit(const Ray& ray, float tMin, float tMax, HitRecord &record) const
    {
        math::Point3D min = center - math::Vector3D(side / 2.0, side / 2.0, side / 2.0);
        math::Point3D max = center + math::Vector3D(side / 2.0, side / 2.0, side / 2.0);

        for (int axis = 0; axis < 3; ++axis)
        {
            double origin, direction, minVal, maxVal;

            if (axis == 0)
            {
                origin = ray.origin.x();
                direction = ray.direction.x;
                minVal = min.x();
                maxVal = max.x();
            }
            else if (axis == 1)
            {
                origin = ray.origin.y();
                direction = ray.direction.y;
                minVal = min.y();
                maxVal = max.y();
            }
            else
            {
                origin = ray.origin.z();
                direction = ray.direction.z;
                minVal = min.z();
                maxVal = max.z();
            }

            double invD = 1.0 / direction;
            double t0 = (minVal - origin) * invD;
            double t1 = (maxVal - origin) * invD;

            if (invD < 0.0)
            {
                std::swap(t0, t1);
            }

            tMin = t0 > tMin ? t0 : tMin;
            tMax = t1 < tMax ? t1 : tMax;

            if (tMax <= tMin)
            {
                return false;
            }
        }

        record.t = tMin;
        record.point = ray.pointAtParameter(record.t);

        math::Vector3D p = record.point - center;
        double bias = 0.001 * side;

        if (std::abs(std::abs(p.x) - side / 2.0) < bias)
        {
            record.normal = { p.x > 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f };
        }
        else if (std::abs(std::abs(p.y) - side / 2.0) < bias)
        {
            record.normal = { 0.0f, p.y > 0.0f ? 1.0f : -1.0f, 0.0f };
        }
        else
        {
            record.normal = { 0.0f, 0.0f, p.z > 0.0f ? 1.0f : -1.0f };
        }

        record.material = material;
        return true;
    }
}
