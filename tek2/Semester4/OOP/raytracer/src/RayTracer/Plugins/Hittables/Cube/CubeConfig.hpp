/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** CubeConfig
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
     * @brief Configuration for the Cube object.
     */
    struct CubeConfig
    {
        math::Point3D position;
        double size;
        std::string material;

        /**
         * @brief Convert a map of strings to a CubeConfig object.
         * @param cubeData The map containing the configuration parameters.
         * @return A CubeConfig object with the parsed parameters.
         * @throws HittableFactoryException if the parameters are invalid or missing.
         */
        static CubeConfig fromMap(const std::unordered_map<std::string, std::string>& cubeData) {
            CubeConfig config;

            try {
                std::vector<std::string> position = utils::StringUtils::getStringList(cubeData.at("position"), ',');
                if (position.size() != 3)
                {
                    throw std::runtime_error("Invalid cube parameter format.");
                }

                config.material = cubeData.at("material");
                config.position = math::Point3D(std::stod(position[0]), std::stod(position[1]), std::stod(position[2]));
                config.size = std::stod(utils::MapUtils::getValueOrDefault<std::string>(cubeData, "size", "1.0"));

                return config;
            } catch (const std::out_of_range& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Missing required cube parameters: " + std::string(e.what()));
            } catch (const std::exception& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Error parsing cube configuration: " + std::string(e.what()));
            }
        }
    };
}