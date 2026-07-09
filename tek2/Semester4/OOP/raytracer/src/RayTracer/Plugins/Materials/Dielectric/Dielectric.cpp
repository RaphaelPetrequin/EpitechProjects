/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Dielectric.cpp
*/

#include "Dielectric.hpp"
#include "RegisterPluginMacro.hpp"
#include "Vector3D.hpp"

namespace raytracer
{
    REGISTER_MATERIAL(Dielectric)

    /**
     * @brief Construct a new Dielectric object with a given refractIndex.
     * @param config The configuration for the Dielectric (DielectricConfig).
     */
    Dielectric::Dielectric(const DielectricConfig &config)
    {
        buildDielectric(config);
    }

    /**
     * @brief Construct a new Dielectric object from a map of parameters.
     * @param dielectricData The map containing the dielectric parameters.
     */
    Dielectric::Dielectric(std::unordered_map<std::string, std::string> dielectricData)
    {
        buildDielectric(DielectricConfig::fromMap(dielectricData));
    }

    /**
     * @brief Scatter a ray off the Dielectric.
     * @param ray The incident ray.
     * @param hit The hit record of the ray with the Dielectric.
     * @param attenuation The attenuation of the scattered ray.
     * @param scattered The scattered ray.
     * @return true If the ray was scattered.
     * @return false Otherwise.
     */
    bool Dielectric::scatter(const Ray &ray, const HitRecord &record, math::Vector3D &attenuation, Ray &scattered, uint &state) const
    {
        const float EPSILON = 0.001f;

        math::Vector3D normalizedDir = unitVector(ray.direction);
        math::Vector3D reflected = math::reflect(normalizedDir, record.normal);
        math::Vector3D outwardNormal;

        float reflectProbability;
        float niOverNt;
        float cosine;

        math::Vector3D refracted;

        attenuation = math::Vector3D(1.0f, 1.0f, 1.0f); // Dielectrics don't absorb

        if (dot(normalizedDir, record.normal) > 0) // Ray is inside the material, exiting
        {
            outwardNormal = -record.normal;
            niOverNt = _refractIndex;
            cosine = _refractIndex * dot(normalizedDir, record.normal); // Multiply by index when exiting
        }
        else // Ray is entering
        {
            outwardNormal = record.normal;
            niOverNt = 1.0f / _refractIndex;
            cosine = -dot(normalizedDir, record.normal);
        }

        if (math::refract(normalizedDir, outwardNormal, niOverNt, refracted))
        {
            reflectProbability = math::schlickReflectionAdjust(cosine, _refractIndex);
        }
        else // Total internal reflection
        {
            reflectProbability = 1.0f;
        }

        if (drand48() < reflectProbability)
        {
            scattered = Ray(record.point + EPSILON * reflected, reflected);
        }
        else
        {
            scattered = Ray(record.point + EPSILON * refracted, refracted);
        }

        return true;
    }
}
