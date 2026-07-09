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

namespace raytracer
{
    /**
     * @brief Configuration for the Metal material.
     */
    struct MetalConfig
    {
        std::vector<double> albedo;
        double blurr;

        /**
         * @brief Convert a map of strings to a MetalConfig object.
         * @param metalConfig The map containing the configuration parameters.
         * @return A MetalConfig object with the parsed parameters.
         * @throws std::runtime_error if the parameters are invalid or missing.
         */
        static MetalConfig fromMap(const std::unordered_map<std::string, std::string>& metalConfig) {
            MetalConfig config;

            try {
                std::vector<std::string> albedostrings = utils::StringUtils::getStringList(metalConfig.at("color"), ',');
                if (albedostrings.size() != 3)
                {
                    THROW_MATERIALFACTORY_EXCEPTION(
                        "Invalid Metal parameter format: expected 3 values for color.");
                }
                config.albedo = {
                    std::stod(albedostrings[0]) / 255,
                    std::stod(albedostrings[1]) / 255,
                    std::stod(albedostrings[2]) / 255
                };
                config.blurr = std::stod(utils::MapUtils::getValueOrDefault<std::string>(metalConfig, "blurr", "0.0"));
                config.blurr = config.blurr > 1.0 ? 1.0 : config.blurr;
                config.blurr = config.blurr < 0.0 ? 0.0 : config.blurr;
                return config;
            } catch (const std::out_of_range& e) {
                THROW_MATERIALFACTORY_EXCEPTION(
                    "Missing required Metal parameters: " + std::string(e.what()));
            } catch (const std::exception& e) {
                THROW_MATERIALFACTORY_EXCEPTION(
                    "Error parsing Metal configuration: " + std::string(e.what()));
            }
        }
    };
}