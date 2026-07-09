/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** LightConfig
*/

#pragma once

#include <StringUtils.hpp>
#include <MapUtils.hpp>

#include <unordered_map>
#include <string>
#include <stdexcept>
#include <vector>

#include "MaterialsFactoryException.hpp"

struct LightConfig
{
    std::vector<double> color;
    double emission;

    static LightConfig fromMap(const std::unordered_map<std::string, std::string>& lightData) {
        LightConfig config;

        try {
            std::vector<std::string> colorStrings = utils::StringUtils::getStringList(lightData.at("color"), ',');
            if (colorStrings.size() != 3)
            {
                THROW_MATERIALFACTORY_EXCEPTION(
                    "Invalid Light parameter format: expected 3 values for color.");
            }
            config.color = {
                std::stod(colorStrings[0]) / 255,
                std::stod(colorStrings[1]) / 255,
                std::stod(colorStrings[2]) / 255
            };
            config.emission = std::stod(utils::MapUtils::getValueOrDefault<std::string>(lightData, "emission", "0.0"));
            return config;
        } catch (const std::out_of_range& e) {
            THROW_MATERIALFACTORY_EXCEPTION(
                "Missing required Light parameters: " + std::string(e.what()));
        } catch (const std::exception& e) {
            THROW_MATERIALFACTORY_EXCEPTION(
                "Error parsing Light configuration: " + std::string(e.what()));
        }
    }
};