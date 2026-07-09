/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** RegisterPluginMacro
*/

#pragma once

#include "HittableFactory.hpp"

#define REGISTER_HITTABLE(className) \
extern "C" void register_plugin() { \
    raytracer::HittableFactory::instance().registerHittable(#className, [](const std::unordered_map<std::string, std::string>& data, auto material) { \
        return std::make_shared<className>(data, material); \
    }); \
}

#define REGISTER_MATERIAL(className) \
extern "C" void register_plugin() { \
    raytracer::HittableFactory::instance().registerMaterial(#className, \
        [](const std::unordered_map<std::string, std::string>& data) -> std::shared_ptr<raytracer::IMaterial> { \
            return std::static_pointer_cast<raytracer::IMaterial>(std::make_shared<className>(data)); \
        }); \
}

