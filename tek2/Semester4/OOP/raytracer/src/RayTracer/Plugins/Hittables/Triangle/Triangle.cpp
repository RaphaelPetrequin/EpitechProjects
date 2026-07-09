/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Triangle.cpp
*/

#include "Triangle.hpp"
#include "RegisterPluginMacro.hpp"

namespace raytracer
{   
    REGISTER_HITTABLE(Triangle)

    /**
     * @brief Construct a new Triangle object
     * @param config The configuration for the triangle (TriangleConfig)
     */
    Triangle::Triangle(const TriangleConfig& config, std::shared_ptr<IMaterial> material)
    {
        buildTriangle(config, material);
    }

    /**
     * @brief Construct a new Triangle object from a map of parameters
     * @param triangleData The map containing the triangle parameters
     */
    Triangle::Triangle(const std::unordered_map<std::string, std::string>& triangleData, std::shared_ptr<IMaterial> material)
    {
        buildTriangle(TriangleConfig::fromMap(triangleData), material);
    }

    /**
     * @brief Build the triangle using the provided configuration
     * @param config The configuration for the triangle (TriangleConfig)
     */
    void Triangle::buildTriangle(const TriangleConfig &config, std::shared_ptr<IMaterial> material)
    {
        v0 = config.vertex1;
        v1 = config.vertex2;
        v2 = config.vertex3;
        this->material = material;
    }

    bool Triangle::hit(const Ray& ray, float tMin, float tMax, HitRecord &record) const
    {
        const double EPSILON = 1e-8;

        math::Vector3D edge1 = v1 - v0;
        math::Vector3D edge2 = v2 - v0;
        math::Vector3D h = ray.direction.cross(edge2);
        double a = edge1.dot(h);

        if (a < EPSILON)
        {
            return false; // Ray is parallel to triangle
        }

        double f = 1.0 / a;
        math::Vector3D s = ray.origin - v0;
        double u = f * s.dot(h);

        if (u < 0.0 || u > 1.0)
        {
            return false;
        }

        math::Vector3D q = s.cross(edge1);
        double v = f * ray.direction.dot(q);

        if (v < 0.0 || u + v > 1.0)
        {
            return false;
        }

        double t = f * edge2.dot(q);
        if (t > tMin && t < tMax)
        {
            record.t = t;
            record.point = ray.pointAtParameter(t);
            record.normal = edge1.cross(edge2).normalize();
            record.material = material;
            return true;
        }

        return false;
    }

    /**
     * @brief Get the bounding box of the triangle
     * @return The bounding box of the triangle
     */
    AABB Triangle::getBoundingBox() const
    {
        return AABB{
            v0.min(v1).min(v2),
            v0.max(v1).max(v2)
        };
    }
}
