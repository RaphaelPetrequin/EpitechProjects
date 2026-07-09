/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Obj.cpp
*/

#include "Obj.hpp"
#include "Point3D.hpp"
#include "RegisterPluginMacro.hpp"
#include "HittableFactory.hpp"

#include <charconv>
#include <fstream>
#include <sstream>
#include <cstring>
#include <iostream>

namespace raytracer
{
    REGISTER_HITTABLE(Obj)

    /**
     * @brief Construct a new Obj object from a map of parameters
     * @param objData The map containing the OBJ parameters
     * @param material The material to apply to the triangles
     */
    Obj::Obj(const std::unordered_map<std::string, std::string>& objData, std::shared_ptr<IMaterial> material)
    {
        buildObj(ObjConfig::fromMap(objData), material);
    }

    /**
     * @brief Construct a new Obj object from a configuration
     * @param config The configuration for the Obj (ObjConfig)
     * @param material The material to apply to the triangles
     */
    Obj::Obj(const ObjConfig& config, std::shared_ptr<IMaterial> material)
    {
        buildObj(config, material);
    }

    /**
     * @brief Build the Obj object using the provided configuration
     * @param config The configuration for the Obj (ObjConfig)
     * @param material The material to apply to the triangles
     */
    void Obj::buildObj(const ObjConfig& config, std::shared_ptr<IMaterial> material)
    {
        offset = config.position;
        scale = config.scale;
        shy = config.shy;
        textureFilename = config.textureFilename;
        if (config.textureFilename != "") {
            hasTexture = true;
            texture = ObjTexture(config.textureFilename);
            if (!texture.isLoaded()) {
                hasTexture = false;
            }
        }
        if (!loadObj(config.filename, material))
        {
            std::cerr << "Failed to load OBJ file: " << config.filename << std::endl;
        }
    }

    /**
     * @brief 
     * 
     * @param face
     * @param i1 
     * @param i2 
     * @param i3 
     */
    inline bool fastSplit3Indices(const std::string& face, 
            int &i1, int &i2, int &i3, 
            int &t1, int &t2, int &t3)
    {
        std::istringstream ss(face);
        std::string v1, v2, v3;

        ss >> v1 >> v2 >> v3;

        auto extractIndices = [](const std::string& token, int& vertexIdx, int& texIdx) {
            vertexIdx = -1;
            texIdx = -1;

            size_t firstSlash = token.find('/');
            size_t secondSlash = token.find('/', firstSlash + 1);

            if (firstSlash == std::string::npos) {
                // Format v
                vertexIdx = std::stoi(token) - 1;
            } else if (secondSlash == std::string::npos) {
                // Format v/t
                vertexIdx = std::stoi(token.substr(0, firstSlash)) - 1;
                texIdx = std::stoi(token.substr(firstSlash + 1)) - 1;
            } else {
                // Format v/t/n or v//n
                vertexIdx = std::stoi(token.substr(0, firstSlash)) - 1;
                if (secondSlash > firstSlash + 1) {
                    texIdx = std::stoi(token.substr(firstSlash + 1, secondSlash - firstSlash - 1)) - 1;
                } else {
                    texIdx = -1;
                }
            }
        };
        extractIndices(v1, i1, t1);
        extractIndices(v2, i2, t2);
        extractIndices(v3, i3, t3);
        return true;
    }


    /**
     * @brief Load a Wavefront .obj file and populate the triangle list
     * @param filename The name of the .obj file
     * @param material The material to apply to the triangles
     * @return true if the file was loaded successfully, false otherwise
     */
    bool Obj::loadObj(const std::string& filename, std::shared_ptr<IMaterial> material)
    {
        if (getLinesFromFile(filename) == false)
        {
            std::cerr << "Failed to open file: " << filename << std::endl;
            return false;
        }
        parseLines();
        triangles.reserve(faceLines.size());
        for (auto &line: faceLines)
        {
            std::istringstream ss(line);

            int i1, i2, i3;
            int t1, t2, t3;
            if (!fastSplit3Indices(line, i1, i2, i3, t1, t2, t3)) {
                std::cerr << "Malformed face line: " << line << std::endl;
                continue;
            }
            if (i1 >= 0 && i2 >= 0 && i3 >= 0 && i1 < vertices.size() && i2 < vertices.size() && i3 < vertices.size()) {
                std::shared_ptr<IMaterial> mat = material;
                if (hasTexture && t1 >= 0 && t2 >= 0 && t3 >= 0 && t1 < texturesVector.size() && t2 < texturesVector.size() && t3 < texturesVector.size()) {
                    mat = material->cloneWithNewColor(texture.getFrequentColor(texturesVector[t1], texturesVector[t2], texturesVector[t3]));
                }
                triangles.push_back(HittableFactory::instance().fromMap(
                    createTriangleData(vertices[i1], vertices[i2], vertices[i3]), "Triangle", mat));
                if (symmetric) {
                    triangles.push_back(HittableFactory::instance().fromMap(
                        createTriangleData(vertices[i1], vertices[i2], vertices[i3], true), "Triangle", mat));
                }
            }
        }
        bvh = BVHNode(triangles, 0);
        std::cout << "Loaded " << triangles.size() << " triangles from " << filename << std::endl;
        std::cout << "\tTexture: " << (hasTexture ? "yes" : "no") << std::endl;
        std::cout << "\tTexture filename: " << textureFilename << std::endl;
        std::cout << "\tSymmetric: " << (symmetric ? "yes" : "no") << std::endl;
        std::cout << "\tShy: " << shy << std::endl;
        std::cout << "\tScale: " << scale.x << ", " << scale.y << ", " << scale.z << std::endl;
        return true;
    }

    std::unordered_map<std::string, std::string> Obj::createTriangleData(
        math::Point3D vertex1,
        math::Point3D vertex2,
        math::Point3D vertex3,
        bool symmetric)
    {
        if (symmetric) {
            vertex1 = math::Point3D(-vertex1.x(), vertex1.y(), vertex1.z());
            vertex2 = math::Point3D(-vertex2.x(), vertex2.y(), vertex2.z());
            vertex3 = math::Point3D(-vertex3.x(), vertex3.y(), vertex3.z());
            std::swap(vertex1, vertex3);
        }
        std::unordered_map<std::string, std::string> triangleData;
        triangleData["vertex1"] = "[" + std::to_string(vertex1.x()) + "," + std::to_string(vertex1.y()) + "," + std::to_string(vertex1.z()) + "]";
        triangleData["vertex2"] = "[" + std::to_string(vertex2.x()) + "," + std::to_string(vertex2.y()) + "," + std::to_string(vertex2.z()) + "]";
        triangleData["vertex3"] = "[" + std::to_string(vertex3.x()) + "," + std::to_string(vertex3.y()) + "," + std::to_string(vertex3.z()) + "]";
        return triangleData;
    }

    bool Obj::getLinesFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
        {
            return false;
        }

        std::string line;
        while (std::getline(file, line))
        {
            lines.push_back(line);
        }
        file.close();
        return true;
    }

    bool Obj::parseLines()
    {
        for (const auto& line : lines) {
            if (line.rfind("v ", 0) == 0) {
                std::istringstream ss(line.substr(2));
                float x, y, z;
                ss >> x >> y >> z;
                math::Point3D v(x, y, z);
                v = v * scale + offset;
                v.coords[0] += shy * v.coords[1];
                vertices.push_back(v);
            } else if (line.rfind("f ", 0) == 0) {
                faceLines.push_back(line.substr(2));
            } else if (line.rfind("vt ", 0) == 0) {
                std::istringstream ss(line.substr(3));
                double u, v;
                ss >> u >> v;
                texturesVector.push_back(std::make_pair(u, v));
            } else if (line.find("s 1") == 0) {
                symmetric = true;
            }
        }
        return true;
    }

    bool Obj::hit(const Ray& ray, float tMin, float tMax, HitRecord& record) const
    {
        return bvh.hit(ray, tMin, tMax, record);
    }
}
