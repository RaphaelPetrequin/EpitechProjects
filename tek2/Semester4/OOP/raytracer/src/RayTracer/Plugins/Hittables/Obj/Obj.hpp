/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Obj.hpp
*/

#pragma once

#include <string>

#include "IHittable.hpp"
#include "AHittable.hpp"
#include "HittableList.hpp"
#include "ObjConfig.hpp"
#include "ObjTexture.hpp"
#include "IMaterial.hpp"
#include "BVH.hpp"

namespace raytracer
{
    /**
     * @class Obj
     * @brief Loads a Wavefront .obj file and constructs a list of triangles
     */
    class Obj : public AHittable
    {
        public:
            Obj(const std::unordered_map<std::string, std::string>& objData, std::shared_ptr<IMaterial> material);
            Obj(const ObjConfig& config, std::shared_ptr<IMaterial> material);

            bool hit(const Ray& ray, float tMin, float tMax, HitRecord& record) const override;
            AABB getBoundingBox() const override { return bvh.getBoundingBox(); }
            math::Point3D centroid() const override { return offset; }

        private:
            std::unordered_map<std::string, std::string> createTriangleData(
                math::Point3D vertex1,
                math::Point3D vertex2,
                math::Point3D vertex3,
                bool symmetric = false);
            
            math::Point3D offset;
            math::Vector3D scale;
            BVHNode bvh;
            bool symmetric = false;
            double shy = 0.0;
            std::vector<std::shared_ptr<IHittable>> triangles;
            
            std::vector<std::string> lines;
            std::vector<math::Point3D> vertices;
            std::vector<std::string> faceLines;
            
            std::string textureFilename;
            ObjTexture texture;
            bool hasTexture = false;
            std::vector<std::pair<double, double>> texturesVector;

            bool getLinesFromFile(const std::string& filename);
            bool parseLines();

            void buildObj(const ObjConfig& config, std::shared_ptr<IMaterial> material);
            bool loadObj(const std::string& filename, std::shared_ptr<IMaterial> material);
    };
}
