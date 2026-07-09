/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TriangleConfig
*/

#pragma once

#include <unordered_map>
#include <string>
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "StringUtils.hpp"
#include "MapUtils.hpp"

namespace raytracer
{
    /**
     * @brief Configuration for the Triangle object.
     */
    struct TriangleConfig
    {
        math::Point3D vertex1;
        math::Point3D vertex2;
        math::Point3D vertex3;

        /**
         * @brief Convert a map of strings to a TriangleConfig object.
         * @param triangleData The map containing the configuration parameters.
         * @return A TriangleConfig object with the parsed parameters.
         * @throws std::runtime_error if the parameters are invalid or missing.
         */
        static TriangleConfig fromMap(const std::unordered_map<std::string, std::string>& triangleData) {
            TriangleConfig config;

            try {
                std::vector<std::string> vertex1 = utils::StringUtils::getStringList(triangleData.at("vertex1"), ',');
                std::vector<std::string> vertex2 = utils::StringUtils::getStringList(triangleData.at("vertex2"), ',');
                std::vector<std::string> vertex3 = utils::StringUtils::getStringList(triangleData.at("vertex3"), ',');
                if (vertex1.size() != 3 || vertex2.size() != 3 || vertex3.size() != 3) 
                {
                    throw std::runtime_error("Invalid triangle parameter format.");
                }

                config.vertex1 = math::Point3D(std::stod(vertex1[0]), std::stod(vertex1[1]), std::stod(vertex1[2]));
                config.vertex2 = math::Point3D(std::stod(vertex2[0]), std::stod(vertex2[1]), std::stod(vertex2[2]));
                config.vertex3 = math::Point3D(std::stod(vertex3[0]), std::stod(vertex3[1]), std::stod(vertex3[2]));
                return config;
            } catch (const std::out_of_range& e) {
                throw std::runtime_error("Missing required triangle parameters.");
            } catch (const std::exception& e) {
                throw std::runtime_error("Error parsing triangle configuration: " + std::string(e.what()));
            }
        }
    };
}