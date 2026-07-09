/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Sphere.cpp
*/

#include "Sphere.hpp"
#include "RegisterPluginMacro.hpp"
#include <cmath>

namespace raytracer
{
    REGISTER_HITTABLE(Sphere)

    /**
     * @brief Construct a new Sphere object
     * @param center The center position of the sphere (Point3D)
     * @param radius The radius of the sphere (Double)
     */
    Sphere::Sphere(const SphereConfig& config, std::shared_ptr<IMaterial> material)
    {
        buildSphere(config, material);
    }

    Sphere::Sphere(const std::unordered_map<std::string, std::string>& sphereData, std::shared_ptr<IMaterial> material)
    {
        buildSphere(SphereConfig::fromMap(sphereData), material);
    }

    void Sphere::buildSphere(const SphereConfig &config, std::shared_ptr<IMaterial> material)
    {
        center = config.position;
        radius = config.radius;
        this->material = material;
    }

    /**
     * @brief Check whether the ray intersects the sphere
     * This method solves the quadratic equation formed by substituting
     * the parametric equation of the ray into the implicit equation of the sphere.
     * It checks if the ray hits (intersects) the sphere by evaluating the discriminant.
     * Equation: a*k² + b*k + c = 0
     * - a = D·D
     * - b = 2 * D·(O - C)
     * - c = (O - C)·(O - C) - R²
     * Where:
     *   - D: ray direction
     *   - O: ray origin
     *   - C: sphere center
     *   - R: radius
     * @param ray A ray with origin and direction
     * @param rec A HitRecord class
     * @return true If the ray intersects with the sphere
     * @return false Otherwise
     */
    bool Sphere::hit(const Ray& ray, float tMin, float tMax, HitRecord &record) const
    {
        math::Vector3D oc = ray.origin - center;
        double a = ray.direction.dot(ray.direction);
        double b = oc.dot(ray.direction);
        double c = oc.dot(oc) - radius * radius;
        double discriminant = b * b - a * c;

        if (discriminant > 0)
        {
            float temp = (-b - sqrt(b * b - a * c)) / a;

            if (temp > tMin && temp < tMax)
            {
                record.t = temp;
                record.point = ray.pointAtParameter(record.t);
                record.normal = (record.point - center) / radius;
                record.material = material;
                return true;
            }

            temp = (-b + sqrt(b * b - a * c)) / a;

            if (temp > tMin && temp < tMax)
            {
                record.t = temp;
                record.point = ray.pointAtParameter(record.t);
                record.normal = (record.point - center) / radius;
                record.material = material;
                return true;
            }
	    }

	    return false;
    }
}
