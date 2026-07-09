/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** CameraConfig
*/

#pragma once

#include <unordered_map>
#include <vector>

#include "Ray.hpp"
#include "Rectangle.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"
#include "Types.hpp"

#include "StringUtils.hpp"
#include "MapUtils.hpp"

namespace raytracer
{
    static const std::unordered_map<std::string, LightingMode> lightingMap = {
        {"None", LightingMode::NONE_LIGHTING},
        {"Sky", LightingMode::SKY_LIGHTING}
    };

    struct CameraConfig
    {
        math::Point3D from;
        math::Point3D at;
        math::Vector3D up = math::Vector3D(0, 1, 0);
        double fov;
        std::vector<int> size;
        double aperture;
        double focusDist;
        LightingMode lighting;
        std::vector<math::Vector3D> colors;

        static CameraConfig fromMap(const std::unordered_map<std::string, std::string>& cameraData) {
            CameraConfig config;

            try {
                std::vector<std::string> position = utils::StringUtils::getStringList(cameraData.at("position"), ',');
                std::vector<std::string> target = utils::StringUtils::getStringList(cameraData.at("target"), ',');
                std::vector<std::string> size = utils::StringUtils::getStringList(cameraData.at("size"), ',');

                if (position.size() != 3 || target.size() != 3 || size.size() != 2)
                {
                    throw std::runtime_error("Invalid camera parameter format.");
                }

                config.from = math::Point3D(std::stod(position[0]), std::stod(position[1]), std::stod(position[2]));
                config.at = math::Point3D(std::stod(target[0]), std::stod(target[1]), std::stod(target[2]));
                config.size = {std::stoi(size[0]), std::stoi(size[1])};
                config.fov = std::stod(utils::MapUtils::getValueOrDefault<std::string>(cameraData, "fov", "90.0"));
                config.aperture = std::stod(utils::MapUtils::getValueOrDefault<std::string>(cameraData, "aperture", "0.0"));
                config.focusDist = std::stod(utils::MapUtils::getValueOrDefault<std::string>(cameraData, "focus_distance", "5.0"));
                config.lighting = lightingMap.at(utils::MapUtils::getValueOrDefault<std::string>(cameraData, "ambient", "None"));

                if (config.lighting == LightingMode::NONE_LIGHTING)
                {
                    config.colors = {math::Vector3D(0, 0, 0)};
                }
                else if (config.lighting == LightingMode::SKY_LIGHTING)
                {
                    try {
                        std::vector<std::vector<std::string>> gradients = utils::StringUtils::getListOfStringList(cameraData.at("colors"), ',');
                        for (const auto& gradient : gradients)
                        {
                            if (gradient.size() != 3)
                            {
                                throw std::runtime_error("Invalid gradient gradient format.");
                            }
                            config.colors.push_back(math::Vector3D(std::stod(gradient[0]) / 255, std::stod(gradient[1]) / 255, std::stod(gradient[2]) / 255));
                        }
                        if (config.colors.size() == 0)
                        {
                            throw std::runtime_error("No gradient colors provided.");
                        }
                    } catch (const std::out_of_range& e) {
                        config.colors = {math::Vector3D(1, 1, 1)};
                    }
                }
                return config;
            }
            catch (const std::out_of_range& e)
            {
                throw std::runtime_error("Missing required camera parameters.");
            }
            catch (const std::exception& e)
            {
                throw std::runtime_error("Error parsing camera configuration: " + std::string(e.what()));
            }
        }
    };
    
}
