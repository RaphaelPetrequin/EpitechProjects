/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Cone.cpp
*/

/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Cone.cpp
*/

#include "Cone.hpp"
#include "RegisterPluginMacro.hpp"
#include <cmath>


namespace raytracer
{
    REGISTER_HITTABLE(Cone)

    Cone::Cone(const ConeConfig& config, std::shared_ptr<IMaterial> material)
    {
        buildCone(config, material);
    }

    Cone::Cone(const std::unordered_map<std::string, std::string>& coneData, std::shared_ptr<IMaterial> material)
    {
        buildCone(ConeConfig::fromMap(coneData), material);
    }

    void Cone::buildCone(const ConeConfig &config, std::shared_ptr<IMaterial> material)
    {
        center = config.position;
        height = config.height;
        radius = config.radius;
        this->material = material;
    }

    bool Cone::hit(const Ray& ray, float tMin, float tMax, HitRecord &record) const
    {
        math::Vector3D oc = ray.origin - center;
        double k = radius / height;
        double k2 = k * k;

        double a = ray.direction.x * ray.direction.x + ray.direction.z * ray.direction.z - k2 * ray.direction.y * ray.direction.y;
        double b = 2 * (oc.x * ray.direction.x + oc.z * ray.direction.z - k2 * oc.y * ray.direction.y);
        double c = oc.x * oc.x + oc.z * oc.z - k2 * oc.y * oc.y;

        double discriminant = b * b - 4 * a * c;

        if (discriminant < 0)
        {
            return false;
        }

        double sqrtDisc = std::sqrt(discriminant);
        double root = (-b - sqrtDisc) / (2 * a);

        if (root < tMin || root > tMax)
        {
            root = (-b + sqrtDisc) / (2 * a);
            if (root < tMin || root > tMax)
            {
                return false;
            }
        }

        double y = ray.origin.y() + root * ray.direction.y;

        if (y < center.y() - height || y > center.y())
        {
            return false;
        }

        record.t = root;
        record.point = ray.pointAtParameter(record.t);
        math::Vector3D normal = record.point - center;
        normal.y = k * std::sqrt(normal.x * normal.x + normal.z * normal.z);
        normal = normal / normal.length();

        if (ray.direction.dot(normal) > 0)
        {
            normal = -normal;
        }

        record.normal = normal;
        record.material = material;
        return true;
    }
}
