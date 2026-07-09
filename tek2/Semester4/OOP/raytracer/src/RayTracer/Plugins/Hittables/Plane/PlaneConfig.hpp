/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** PlaneConfig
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
    struct PlaneConfig
    {
        math::Point3D position;
        math::Vector3D normal;

        /**
         * @brief Convert a map of strings to a PlaneConfig object.
         * @param planeData The map containing the configuration parameters.
         * @return A PlaneConfig object with the parsed parameters.
         * @throws HittableFactoryException if the parameters are invalid or missing.
         */
        static PlaneConfig fromMap(const std::unordered_map<std::string, std::string>& planeData) {
            PlaneConfig config;

            try {
                std::vector<std::string> position = utils::StringUtils::getStringList(planeData.at("position"), ',');
                std::vector<std::string> normal = utils::StringUtils::getStringList(planeData.at("normal"), ',');
                if (position.size() != 3 || normal.size() != 3)
                {
                    throw std::runtime_error("Invalid plane parameter format.");
                }

                config.position = math::Point3D(std::stod(position[0]), std::stod(position[1]), std::stod(position[2]));
                config.normal = math::Vector3D(std::stod(normal[0]), std::stod(normal[1]), std::stod(normal[2]));
                return config;
            } catch (const std::out_of_range& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Missing required plane parameters: " + std::string(e.what()));
            } catch (const std::exception& e) {
                THROW_HITTABLEFACTORY_EXCEPTION(
                    "Error parsing plane configuration: " + std::string(e.what()));
            }
        }
    };
}