/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Light.cpp
*/

#include "Light.hpp"
#include "Vector3D.hpp"
#include "RegisterPluginMacro.hpp"

namespace raytracer
{
    REGISTER_MATERIAL(Light)

    void Light::buildLight(const LightConfig &config)
    {
        _emissionColor = math::Vector3D(config.color[0], config.color[1], config.color[2]);
        _emissionStrength = config.emission;
    }

    /**
     * @brief Construct a new Light object with a given emission color and strength.
     * @param config The configuration for the Light (LightConfig).
     */
    Light::Light(const LightConfig &config)
    {
        buildLight(config);
    }

    /**
     * @brief Construct a new Light object from a map of parameters.
     * @param lightData The map containing the Light parameters.
     */
    Light::Light(std::unordered_map<std::string, std::string> lightData)
    {
        buildLight(LightConfig::fromMap(lightData));
    }

    math::Vector3D Light::emitted() const
    {
        return _emissionColor * _emissionStrength;
    }

    /**
     * @brief Scatter a ray off the Light.
     * @param ray The incident ray.
     * @param hit The hit record of the ray with the Light.
     * @param attenuation The attenuation of the scattered ray.
     * @param scattered The scattered ray.
     * @return true If the ray was scattered.
     * @return false Otherwise.
     */
    bool Light::scatter(const Ray &ray, const HitRecord &record, math::Vector3D &attenuation, Ray &scattered, uint &state) const
    {
        return false;
    }
}
