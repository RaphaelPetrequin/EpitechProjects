/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Lambertian.cpp
*/

#include "RegisterPluginMacro.hpp"
#include "Lambertian.hpp"
#include "Vector3D.hpp"

namespace raytracer
{
    REGISTER_MATERIAL(Lambertian)

    /**
     * @brief Construct a new Lambertian object with a given albedo.
     * @param config The configuration for the Lambertian (LambertianConfig).
     */
    Lambertian::Lambertian(LambertianConfig config)
    {
        buildLambertian(config);
    }

    /**
     * @brief Construct a new Lambertian object from a map of parameters.
     * @param lambertianData The map containing the Lambertian parameters.
     */
    Lambertian::Lambertian(std::unordered_map<std::string, std::string> lambertianData)
    {
        buildLambertian(LambertianConfig::fromMap(lambertianData));
    }

    /**
     * @brief Build the Lambertian using the provided configuration
     * @param config The configuration for the Lambertian (LambertianConfig)
     */
    void Lambertian::buildLambertian(const LambertianConfig &config)
    {
        _albedo = math::Vector3D(config.albedo[0], config.albedo[1], config.albedo[2]);
    }

    /**
     * @brief Scatter a ray off the Lambertian.
     * @param ray The incident ray.
     * @param hit The hit record of the ray with the Lambertian.
     * @param attenuation The attenuation of the scattered ray.
     * @param scattered The scattered ray.
     * @return true If the ray was scattered.
     * @return false Otherwise.
     */
    bool Lambertian::scatter(const Ray &ray, const HitRecord &record, math::Vector3D &attenuation, Ray &scattered, uint &state) const
    {
        math::Vector3D scatterDirection = math::randomHemisphereDirection(record.normal, state);
        // math::Vector3D scatterDirection = record.normal + math::Vector3D::randomInUnitSphere();

        if (scatterDirection.nearZero())
        {
            scatterDirection = record.normal;
        }

        scattered = Ray(record.point, scatterDirection);
        attenuation = _albedo;
        return true;
    }
}
