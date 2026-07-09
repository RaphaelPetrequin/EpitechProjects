/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Cylinder.cpp
*/

#include "Cylinder.hpp"
#include "RegisterPluginMacro.hpp"

#include <cmath>

namespace raytracer
{
    REGISTER_HITTABLE(Cylinder)

    /**
     * @brief Construct a new Cylinder object
     * @param config The configuration for the cylinder (CylinderConfig)
     */
    Cylinder::Cylinder(const CylinderConfig& config, std::shared_ptr<IMaterial> material)
    {
        buildCylinder(config, material);
    }

    /**
     * @brief Construct a new Cylinder object from a map of parameters
     * @param cylinderData The map containing the cylinder parameters
     */
    Cylinder::Cylinder(const std::unordered_map<std::string, std::string>& cylinderData, std::shared_ptr<IMaterial> material)
    {
        buildCylinder(CylinderConfig::fromMap(cylinderData), material);
    }

    /**
     * @brief Build the cylinder using the provided configuration
     * @param config The configuration for the cylinder (CylinderConfig)
     */
    void Cylinder::buildCylinder(const CylinderConfig &config, std::shared_ptr<IMaterial> material)
    {
        center = config.position;
        radius = config.radius;
        height = config.height;
        this->material = material;
    }

    bool Cylinder::hit(const Ray& ray, float tMin, float tMax, HitRecord &record) const
    {
        math::Vector3D oc = ray.origin - center;

        double a = ray.direction.x * ray.direction.x + ray.direction.z * ray.direction.z;
        double b = 2.0 * (oc.x * ray.direction.x + oc.z * ray.direction.z);
        double c = oc.x * oc.x + oc.z * oc.z - radius * radius;
        double discriminant = b * b - 4 * a * c;

        double closest_t = tMax;
        bool hit_anything = false;

        if (discriminant >= 0)
        {
            double sqrtDisc = std::sqrt(discriminant);
            for (int i = 0; i < 2; ++i)
            {
                double temp = (-b + (i == 0 ? -sqrtDisc : sqrtDisc)) / (2.0 * a);
                if (temp > tMin && temp < closest_t)
                {
                    math::Point3D p = ray.pointAtParameter(temp);
                    double y = p.y() - center.y();

                    if (height <= 0 || (y >= -height / 2 && y <= height / 2))
                    {
                        closest_t = temp;
                        record.t = temp;
                        record.point = p;
                        record.normal = math::Vector3D(p.x() - center.x(), 0, p.z() - center.z()).normalize();
                        record.material = material;
                        hit_anything = true;
                    }
                }
            }
        }

        if (height > 0)
        {
            double halfH = height / 2.0;

            for (int i = 0; i < 2; ++i)
            {
                double capY = center.y() + (i == 0 ? halfH : -halfH);
                double t = (capY - ray.origin.y()) / ray.direction.y;

                if (t > tMin && t < closest_t)
                {
                    math::Point3D p = ray.pointAtParameter(t);
                    double dx = p.x() - center.x();
                    double dz = p.z() - center.z();

                    if (dx * dx + dz * dz <= radius * radius)
                    {
                        closest_t = t;
                        record.t = t;
                        record.point = p;
                        record.normal = math::Vector3D(0, i == 0 ? 1 : -1, 0);
                        record.material = material;
                        hit_anything = true;
                    }
                }
            }
        }

        return hit_anything;
    }
}
