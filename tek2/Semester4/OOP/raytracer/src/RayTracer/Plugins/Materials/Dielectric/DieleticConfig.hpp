/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** DieleticConfig
*/

#pragma once

#include <unordered_map>
#include <string>
#include <stdexcept>

#include "MaterialsFactoryException.hpp"

struct DielectricConfig
{
    float refractIndex;

    static DielectricConfig fromMap(const std::unordered_map<std::string, std::string>& dielectricData) {
        DielectricConfig config;

        try {
            config.refractIndex = std::stof(dielectricData.at("refractIndex"));
            return config;
        } catch (const std::out_of_range& e) {
            THROW_MATERIALFACTORY_EXCEPTION(
                "Missing required Dielectric parameters: " + std::string(e.what()));
        } catch (const std::exception& e) {
            THROW_MATERIALFACTORY_EXCEPTION(
                "Error parsing dielectric configuration: " + std::string(e.what()));
        }
    }
};