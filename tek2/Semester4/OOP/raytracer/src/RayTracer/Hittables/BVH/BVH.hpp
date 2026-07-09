/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** BVH
*/

#pragma once

#include <memory>
#include <vector>

#include "AABB.hpp"
#include "IHittable.hpp"
#include "AHittable.hpp"

namespace raytracer
{
    class BVHNode {
        public:
            BVHNode() = default;
            BVHNode(std::vector<std::shared_ptr<IHittable>> triangles, size_t depth);

            AABB getBoundingBox() const { return _bbox; } 
            bool isLeaf() const { return _triangles.size() > 0; }
            bool hit(const Ray& ray, float tMin, float tMax, HitRecord& record) const;
        private:
            AABB _bbox;
            std::unique_ptr<BVHNode> _left;
            std::unique_ptr<BVHNode> _right;
            std::vector<std::shared_ptr<IHittable>> _triangles;
    };
}
