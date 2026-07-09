/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Metal.hpp
*/

#pragma once

#include "IMaterial.hpp"
#include "AMaterial.hpp"
#include "MetalConfig.hpp"

namespace raytracer
{
    class HitRecord;
    /**
     * @brief A class that represents a metal material in the raytracer.
     */
    class Metal : public AMaterial
    {
        private:
            math::Vector3D _albedo; ///< The albedo of the metal.
            double _blurr;          ///< The blurriness of the metal.
            void buildMetal(const MetalConfig &config);

        public:
            Metal(std::unordered_map<std::string, std::string> metalData);
            Metal(const MetalConfig &config);
            Metal() = default;
            ~Metal() = default;

            std::shared_ptr<IMaterial> cloneWithNewColor(math::Point3D color) const override {
                return std::make_shared<Metal>(MetalConfig{std::vector<double>{color.x(), color.y(), color.z()}, _blurr});
            }

            std::shared_ptr<IMaterial> clone() const override {
                return std::make_shared<Metal>(MetalConfig{std::vector<double>{_albedo.x, _albedo.y, _albedo.z}, _blurr});
            }

            bool scatter(const Ray &in, const HitRecord &hit, math::Vector3D &attenuation, Ray &scattered, uint &state) const override;
    };
}
