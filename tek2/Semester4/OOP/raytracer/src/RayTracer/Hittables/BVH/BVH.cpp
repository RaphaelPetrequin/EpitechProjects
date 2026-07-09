/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** BVH
*/

#include "BVH.hpp"

#include <algorithm>

namespace raytracer
{
    /**
     * @brief Sort triangles based on their centroids along the specified axis
     * @param triangles The triangles to be sorted
     * @param axis The axis to sort by (0 = x, 1 = y, 2 = z)
     */
    inline void sortTriangles(std::vector<std::shared_ptr<IHittable>>& triangles, int axis)
    {
        std::vector<std::pair<size_t, double>> indexedCentroids;
        indexedCentroids.reserve(triangles.size());

        for (size_t i = 0; i < triangles.size(); ++i) {
            indexedCentroids.emplace_back(i, triangles[i]->centroid()[axis]);
        }

        // Sort by axis
        std::sort(indexedCentroids.begin(), indexedCentroids.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
            });

        std::vector<std::shared_ptr<IHittable>> sortedTriangles;
        sortedTriangles.reserve(triangles.size());

        for (const auto& [index, _] : indexedCentroids) {
            sortedTriangles.push_back(triangles[index]);
        }

        triangles = std::move(sortedTriangles);
    }

    /**
     * @brief Construct a new BVHNode object
     * @param triangles The triangles to be stored in the node
     * @param depth The depth of the node in the BVH tree
     */
    BVHNode::BVHNode(std::vector<std::shared_ptr<IHittable>> triangles, size_t depth)
    {    
        if (triangles.empty()) return;

        // AABB creation
        _bbox = triangles[0]->getBoundingBox();
        for (size_t i = 1; i < triangles.size(); ++i) {
            _bbox.min = _bbox.min.min(triangles[i]->getBoundingBox().min);
            _bbox.max = _bbox.max.max(triangles[i]->getBoundingBox().max);
        }
    
        // Leaf creation
        if (triangles.size() <= 2) {
            _triangles = triangles;
            _left = nullptr;
            _right = nullptr;
            return;
        }

    
        // Best axis selection
        AABB centroidBox = { triangles[0]->centroid(), triangles[0]->centroid() };
        for (size_t i = 1; i < triangles.size(); ++i) {
            math::Point3D c = triangles[i]->centroid();
            centroidBox.min = centroidBox.min.min(c);
            centroidBox.max = centroidBox.max.max(c);
        }
        math::Point3D extent = {
            centroidBox.max.x() - centroidBox.min.x(),
            centroidBox.max.y() - centroidBox.min.y(),
            centroidBox.max.z() - centroidBox.min.z()
        };
        int axis = (extent.x() > extent.y() && extent.x() > extent.z()) ? 0 :
                    (extent.y() > extent.z()) ? 1 : 2;
            
        sortTriangles(triangles, axis);
    
        // Split sorted triangles into two groups
        size_t mid = triangles.size() / 2;
        std::vector<std::shared_ptr<IHittable>> leftTris(triangles.begin(), triangles.begin() + mid);
        std::vector<std::shared_ptr<IHittable>> rightTris(triangles.begin() + mid, triangles.end());
        _left = std::make_unique<BVHNode>(leftTris, depth + 1);
        _right = std::make_unique<BVHNode>(rightTris, depth + 1);    
    }

    /**
     * @brief Check if the ray hits the BVH node
     * @param ray The ray to check for intersection
     * @param record The hit record to fill if a hit occurs
     * @return true if the ray hits the BVH node, false otherwise
     */
    bool BVHNode::hit(const Ray& ray, float tMin, float tMax, HitRecord& record) const
    {
        if (!_bbox.intersect(ray, tMin, tMax)) return false;
    
        if (isLeaf()) {
            HitRecord tempRecord;
            bool hitAnything = false;
            float closestSoFar = tMax;
            for (auto tri : _triangles) {
                if (tri->hit(ray, tMin, closestSoFar, tempRecord))
                {
                    hitAnything = true;
                    closestSoFar = tempRecord.t;
                    record = tempRecord;
                }
            }
            return hitAnything;
        }
    
        bool hitLeft = _left == nullptr ? false : _left->hit(ray, tMin, tMax, record);
        bool hitRight = _right == nullptr ? false : _right->hit(ray, tMin, tMax, record);
    
        return hitLeft || hitRight;
    }
}