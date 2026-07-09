/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** HittableList.cpp
*/

#include "HittableList.hpp"

namespace raytracer
{
    /**
     * @brief Construct a new HittableList object
     */
    HittableList::HittableList() {}

    /**
     * @brief Construct a new HittableList object
     * @param object Object to add to the list
     */
    HittableList::HittableList(std::shared_ptr<IHittable> object)
    {
        add(object);
    }

    /**
     * @brief Clear the list of objects
     */
    void HittableList::clear()
    {
        objects.clear();
    }

    /**
     * @brief Check if the list is empty
     * @return True if the list is empty, False otherwise
     */
    bool HittableList::empty() const
    {
        return objects.empty();
    }

    /**
     * @brief Get the size of the list
     * @return Size of the list
     */
    size_t HittableList::size() const
    {
        return objects.size();
    }

    /**
     * @brief Add an object to the list
     * @param object Object to add
     */
    void HittableList::add(std::shared_ptr<IHittable> object)
    {
        objects.push_back(object);
    }

    /**
     * @brief Check if a ray hits any object in the list
     * @param ray Ray to check
     * @param tMin Minimum
     * @param tMax Maximum
     * @param record Record of the hit
     * @return True If the ray hits any object and False Otherwise
     */
    bool HittableList::hit(const Ray &ray, float tMin, float tMax, HitRecord &record) const
    {
        HitRecord tempRecord;
        bool hitAnything = false;
        float closestSoFar = tMax;

        for (const auto& object : objects)
        {
            if (object->hit(ray, tMin, closestSoFar, tempRecord))
            {
                hitAnything = true;
                closestSoFar = tempRecord.t;
                record = tempRecord;
            }
        }

        return hitAnything;
    }

    /**
     * @brief Get the centroid of the list
     * @return Centroid of the list
     */
    math::Point3D HittableList::centroid() const
    {
        if (empty())
            return math::Point3D(0, 0, 0);

        math::Point3D centroid(0, 0, 0);
        for (const auto& object : objects)
        {
            centroid = centroid + object->centroid();
        }
        return centroid / static_cast<float>(objects.size());
    }

    /**
     * @brief Get the bounding box of the list
     * @return Bounding box of the list
     */
    AABB HittableList::getBoundingBox() const
    {
        if (empty())
            return AABB(math::Point3D(0, 0, 0), math::Point3D(0, 0, 0));

        AABB bbox = objects[0]->getBoundingBox();
        for (const auto& object : objects)
        {
            bbox = bbox.merge(object->getBoundingBox());
        }
        return bbox;
    }
}
