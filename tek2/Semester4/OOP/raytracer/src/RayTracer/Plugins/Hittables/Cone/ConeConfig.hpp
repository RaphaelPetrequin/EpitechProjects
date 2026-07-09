/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ConeConfig
*/

#pragma once

#include <unordered_map>
#include <vector>
#include <string>
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "StringUtils.hpp"
#include "MapUtils.hpp"
#include "HittableFactoryException.hpp"

namespace raytracer
{
    /**
     * @brief Configuration for the Cone object.
     */
    struct ConeConfig
    {
        math::Point3D position;
        double height;
        double radius;
        std::string material;

        /**
         * @brief Convert a map of strings to a ConeConfig object.
         * @param coneData The map containing the configuration parameters.
         * @return A ConeConfig object with the parsed parameters.
         * @throws HittableFactoryException if the parameters are invalid or missing.
         */
        static ConeConfig fromMap(const std::unordered_map<std::string, std::string>& coneData) {
            ConeConfig config;

            try {
                std::vector<std::string> position = utils::StringUtils::getStringList(coneData.at("position"), ',');
                if (position.size() != 3)
                {
                    throw std::runtime_error("Invalid cone parameter format.");
                }

                config.material = coneData.at("material");
                config.position = math::Point3D(std::stod(position[0]), std::stod(position[1]), std::stod(position[2]));
                config.radius = std::stod(utils::MapUtils::getValueOrDefault<std::string>(coneData, "radius", "1.0"));
                config.height = std::stod(utils::MapUtils::getValueOrDefault<std::string>(coneData, "height", "1.0"));

                return config;
            } catch (const std::out_of_range& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Missing required cone parameters: " + std::string(e.what()));
            } catch (const std::exception& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Error parsing cone configuration: " + std::string(e.what()));
            }
        }
    };
}