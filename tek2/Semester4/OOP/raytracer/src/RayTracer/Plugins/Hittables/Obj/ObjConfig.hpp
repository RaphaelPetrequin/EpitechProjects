/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ObjConfig
*/

#pragma once

#include <unordered_map>
#include <string>
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "StringUtils.hpp"
#include "MapUtils.hpp"
#include "HittableFactoryException.hpp"

namespace raytracer
{
    /**
     * @brief Configuration for the Plane object.
     */
    struct ObjConfig
    {
        std::string filename;
        std::string textureFilename;
        math::Point3D position;
        math::Vector3D scale;
        double shy = 0.0;
        

        /**
         * @brief Convert a map of strings to a ObjConfig object.
         * @param objData The map containing the configuration parameters.
         * @return A ObjConfig object with the parsed parameters.
         * @throws HittableFactoryException if the parameters are invalid or missing.
         */
        static ObjConfig fromMap(const std::unordered_map<std::string, std::string>& objData) {
            ObjConfig config;

            try {
                config.filename = objData.at("filename");
                std::vector<std::string> position = utils::StringUtils::getStringList(objData.at("position"), ',');
                try {
                    double singleScale = std::stod(objData.at("scale"));
                    config.scale = math::Vector3D(singleScale, singleScale, singleScale);
                } catch (const std::invalid_argument& e) {
                    std::vector<std::string> scale = utils::StringUtils::getStringList(utils::MapUtils::getValueOrDefault<std::string>(objData, "scale", "[1, 1, 1]"), ',');
                    if (position.size() != 3 || scale.size() != 3) {
                        throw std::runtime_error("Invalid cylinder parameter format.");
                    }
                    config.scale = math::Vector3D(std::stod(scale[0]), std::stod(scale[1]), std::stod(scale[2]));
                } catch (const std::out_of_range& e) {
                    config.scale = math::Vector3D(1.0, 1.0, 1.0);
                }
                config.textureFilename = utils::MapUtils::getValueOrDefault<std::string>(objData, "texture", "");
                config.shy = std::stod(utils::MapUtils::getValueOrDefault<std::string>(objData, "shy", "0"));
                config.position = math::Point3D(std::stod(position[0]), std::stod(position[1]), std::stod(position[2]));
                return config;
            } catch (const std::out_of_range& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Missing required obj parameters: " + std::string(e.what()));
            } catch (const std::exception& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Error parsing obj configuration: " + std::string(e.what()));
            }
        }
    };
}