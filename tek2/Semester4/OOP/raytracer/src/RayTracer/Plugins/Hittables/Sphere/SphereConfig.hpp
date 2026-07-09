/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** SphereConfig
*/

#pragma once

#include <unordered_map>
#include <vector>

#include "Ray.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"

#include "StringUtils.hpp"
#include "MapUtils.hpp"
#include "HittableFactoryException.hpp"

namespace raytracer
{
    /**
     * @brief Configuration for the Sphere object.
     */
    struct SphereConfig
    {
        math::Point3D position;
        double radius;

        /**
         * @brief Convert a map of strings to a SphereConfig object.
         * @param sphereData The map containing the configuration parameters.
         * @return A SphereConfig object with the parsed parameters.
         * @throws HittableFactoryException if the parameters are invalid or missing.
         */
        static SphereConfig fromMap(const std::unordered_map<std::string, std::string>& sphereData) {
            SphereConfig config;

            try {
                std::vector<std::string> position = utils::StringUtils::getStringList(sphereData.at("position"), ',');
                if (position.size() != 3)
                {
                    throw std::runtime_error("Invalid sphere parameter format.");
                }

                config.position = math::Point3D(std::stod(position[0]), std::stod(position[1]), std::stod(position[2]));
                config.radius = std::stod(utils::MapUtils::getValueOrDefault<std::string>(sphereData, "radius", "1.0"));

                return config;
            } catch (const std::out_of_range& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Missing required sphere parameters: " + std::string(e.what()));
            } catch (const std::exception& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Error parsing sphere configuration: " + std::string(e.what()));
            }
        }
    };
}
