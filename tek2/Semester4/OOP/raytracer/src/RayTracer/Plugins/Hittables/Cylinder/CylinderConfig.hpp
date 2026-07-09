/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** CylinderConfig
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
     * @brief Configuration for the Cylinder object.
     */
    struct CylinderConfig
    {
        math::Point3D position;
        double radius;
        double height;
        std::string material;

        /**
         * @brief Convert a map of strings to a CylinderConfig object.
         * @param cylinderData The map containing the configuration parameters.
         * @return A CylinderConfig object with the parsed parameters.
         * @throws HittableFactoryException if the parameters are invalid or missing.
         */
        static CylinderConfig fromMap(const std::unordered_map<std::string, std::string>& cylinderData) {
            CylinderConfig config;

            try {
                std::vector<std::string> position = utils::StringUtils::getStringList(cylinderData.at("position"), ',');
                if (position.size() != 3)
                {
                    throw std::runtime_error("Invalid cylinder parameter format.");
                }

                config.material = cylinderData.at("material");
                config.position = math::Point3D(std::stod(position[0]), std::stod(position[1]), std::stod(position[2]));
                config.radius = std::stod(utils::MapUtils::getValueOrDefault<std::string>(cylinderData, "radius", "1.0"));
                config.height = std::stod(utils::MapUtils::getValueOrDefault<std::string>(cylinderData, "height", "1.0"));

                return config;
            } catch (const std::out_of_range& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Missing required cylinder parameters: " + std::string(e.what()));
            } catch (const std::exception& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Error parsing cylinder configuration: " + std::string(e.what()));
            }
        }
    };
}