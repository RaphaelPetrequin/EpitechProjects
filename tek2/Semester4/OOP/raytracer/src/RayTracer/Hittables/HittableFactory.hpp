/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** HittableFactory
*/

#pragma once

#include <memory>
#include <unordered_map>
#include <string>
#include <functional>
#include <stdexcept>

#include "IHittable.hpp"
#include "AHittable.hpp"
#include "IMaterial.hpp"
#include "HittableFactoryException.hpp"

namespace raytracer
{
    using HittableConstructor = std::function<std::shared_ptr<IHittable>(
        const std::unordered_map<std::string, std::string>&,
        std::shared_ptr<IMaterial>)>;

    using MaterialConstructor = std::function<std::shared_ptr<IMaterial>(
        const std::unordered_map<std::string, std::string>&)>;

    class HittableFactory {
    public:
        HittableFactory();

        static HittableFactory& instance();

        static std::shared_ptr<IHittable> fromMap(
            const std::unordered_map<std::string, std::string>& data,
            std::string name);
        static std::shared_ptr<IHittable> fromMap(
            const std::unordered_map<std::string, std::string>& data,
            std::string name,
            std::shared_ptr<IMaterial> material);

        void registerHittable(const std::string& name, HittableConstructor ctor);
        void registerMaterial(const std::string& name, MaterialConstructor ctor);

        void initPlugins();
        void loadPlugin(const std::string& path);

    private:
        std::unordered_map<std::string, HittableConstructor> _hittableMap;
        std::unordered_map<std::string, MaterialConstructor> _materialMap;
        std::vector<void*> _handles;
    };
}