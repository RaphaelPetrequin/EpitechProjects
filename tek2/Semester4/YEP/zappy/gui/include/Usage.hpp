/*
** EPITECH PROJECT, 2024
** gui
** File description:
** Usage.hpp
*/

#pragma once

#include "raylib.h"

#include <string>

/**
 * @brief Parses a string to extract an ID.
 *
 * The ID can be prefixed with '#' or not. If the string is empty or cannot be parsed,
 * it returns -1.
 *
 * @param idStr The string containing the ID.
 * @return The parsed ID, or -1 if parsing fails.
 */
inline int parseID(const std::string& idStr)
{
    if (idStr.empty())
    {
        return -1;
    }

    try
    {
        if (idStr[0] == '#')
        {
            return std::stoi(idStr.substr(1));
        }
        else
        {
            return std::stoi(idStr);
        }
    }
    catch (const std::invalid_argument&)
    {
        std::cerr << "Invalid argument\n";
        return -1;
    }
    catch (const std::out_of_range&)
    {
        std::cerr << "Out of range\n";
        return -1;
    }
}

/**
 * @brief Checks if a ray intersects with a bounding box.
 *
 * @param ray The ray to check for intersection.
 * @param box The bounding box to check against.
 * @return true if the ray intersects the box, false otherwise.
 */
static bool RayIntersectsBox(const Ray& ray, const BoundingBox& box)
{
    float tmin = (box.min.x - ray.position.x) / ray.direction.x;
    float tmax = (box.max.x - ray.position.x) / ray.direction.x;
    if (tmin > tmax) std::swap(tmin, tmax);

    float tymin = (box.min.y - ray.position.y) / ray.direction.y;
    float tymax = (box.max.y - ray.position.y) / ray.direction.y;
    if (tymin > tymax) std::swap(tymin, tymax);

    if ((tmin > tymax) || (tymin > tmax))
        return false;

    if (tymin > tmin)
        tmin = tymin;
    if (tymax < tmax)
        tmax = tymax;

    float tzmin = (box.min.z - ray.position.z) / ray.direction.z;
    float tzmax = (box.max.z - ray.position.z) / ray.direction.z;
    if (tzmin > tzmax) std::swap(tzmin, tzmax);

    if ((tmin > tzmax) || (tzmin > tmax))
        return false;

    return true;
}