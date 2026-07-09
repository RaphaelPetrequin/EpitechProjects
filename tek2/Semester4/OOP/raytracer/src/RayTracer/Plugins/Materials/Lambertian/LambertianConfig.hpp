/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DieleticConfig
*/

#pragma once

#include <StringUtils.hpp>

#include <unordered_map>
#include <string>
#include <stdexcept>
#include <vector>

#include "MaterialsFactoryException.hpp"

struct LambertianConfig
{
    std::vector<double> albedo;

    static LambertianConfig fromMap(const std::unordered_map<std::string, std::string>& lambertianData) {
        LambertianConfig config;

        try {
            std::vector<std::string> albedoStrings = utils::StringUtils::getStringList(lambertianData.at("color"), ',');
            if (albedoStrings.size() != 3)
            {
                THROW_MATERIALFACTORY_EXCEPTION(
                    "Invalid Lambertian parameter format: expected 3 values for color.");
            }
            config.albedo = {
                std::stod(albedoStrings[0]) / 255,
                std::stod(albedoStrings[1]) / 255,
                std::stod(albedoStrings[2]) / 255
            };
            return config;
        } catch (const std::out_of_range& e) {
            THROW_MATERIALFACTORY_EXCEPTION(
                "Missing required Lambertian parameters: " + std::string(e.what()));
        } catch (const std::exception& e) {
            THROW_MATERIALFACTORY_EXCEPTION(
                "Error parsing Lambertian configuration: " + std::string(e.what()));
        }
    }
};