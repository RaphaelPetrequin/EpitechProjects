/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Plane.cpp
*/

#include "Plane.hpp"
#include "RegisterPluginMacro.hpp"
#include <cmath>

namespace raytracer
{
    REGISTER_HITTABLE(Plane)

    /**
     * @brief Construct a new Plane object
     * @param config The configuration for the plane (PlaneConfig)
     */
    Plane::Plane(const PlaneConfig& config, std::shared_ptr<IMaterial> material)
    {
        buildPlane(config, material);
    }

    /**
     * @brief Construct a new Plane object from a map of parameters
     * @param planeData The map containing the plane parameters
     */
    Plane::Plane(const std::unordered_map<std::string, std::string>& planeData, std::shared_ptr<IMaterial> material)
    {
        buildPlane(PlaneConfig::fromMap(planeData), material);
    }

    /**
     * @brief Build the plane using the provided configuration
     * @param config The configuration for the plane (PlaneConfig)
     */
    void Plane::buildPlane(const PlaneConfig &config, std::shared_ptr<IMaterial> material)
    {
        point = config.position;
        normal = config.normal;
        this->material = material;
    }

    /**
     * @brief Checks if a ray intersects the plane.
     * Solves the plane equation: dot(N, (P - P0)) = 0
     * Intersects when dot(N, ray.direction) ≠ 0 and result t ∈ [tMin, tMax]
     * @param ray The ray to test for intersection
     * @param tMin Minimum t value
     * @param tMax Maximum t value
     * @param record A record to store hit information
     * @return true If the ray intersects with the plane
     * @return false Otherwise
     */
    bool Plane::hit(const Ray& ray, float tMin, float tMax, HitRecord &record) const
    {
        double denom = normal.dot(ray.direction);

        if (std::fabs(denom) > 1e-6)
        {
            math::Vector3D p0l0 = point - ray.origin;
            double t = p0l0.dot(normal) / denom;

            if (t >= tMin && t <= tMax)
            {
                record.t = t;
                record.point = ray.pointAtParameter(t);
                record.normal = normal;
                record.material = material;
                return true;
            }
        }

        return false;
    }
}
