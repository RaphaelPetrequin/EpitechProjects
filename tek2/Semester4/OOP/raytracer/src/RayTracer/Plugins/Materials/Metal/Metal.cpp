/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Metal.cpp
*/

#include "Metal.hpp"
#include "RegisterPluginMacro.hpp"
#include "Vector3D.hpp"

namespace raytracer
{
    REGISTER_MATERIAL(Metal)

    /**
     * @brief Construct a new Metal object with a given albedo and blurriness.
     * @param config The configuration for the Metal (MetalConfig).
     */
    Metal::Metal(const MetalConfig &config)
    {
        buildMetal(config);
    }

    /**
     * @brief Construct a new Metal object from a map of parameters.
     * @param metalData The map containing the Metal parameters.
     */
    Metal::Metal(std::unordered_map<std::string, std::string> metalData)
    {
        buildMetal(MetalConfig::fromMap(metalData));
    }

    /**
     * @brief Build the Metal using the provided configuration
     * @param config The configuration for the Metal (MetalConfig)
     */
    void Metal::buildMetal(const MetalConfig &config)
    {
        _albedo = math::Vector3D(config.albedo[0], config.albedo[1], config.albedo[2]);
        _blurr = config.blurr;
    }

    /**
     * @brief Scatter a ray off the metal.
     * @param ray The incident ray.
     * @param hit The hit record of the ray with the metal.
     * @param attenuation The attenuation of the scattered ray.
     * @param scattered The scattered ray.
     * @return true If the ray was scattered.
     * @return false Otherwise.
     */
    bool Metal::scatter(const Ray &ray, const HitRecord &record, math::Vector3D &attenuation, Ray &scattered, uint &state) const
    {
        math::Vector3D reflected = math::reflect(math::unitVector(ray.direction), record.normal);
        scattered = Ray(record.point, reflected + _blurr * math::Vector3D::randomInUnitSphere());
        attenuation = _albedo;
        return (math::dot(scattered.direction, record.normal) > 0);
    }
}