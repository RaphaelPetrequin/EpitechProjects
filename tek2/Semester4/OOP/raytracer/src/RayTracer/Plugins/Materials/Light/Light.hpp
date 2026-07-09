/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Light.hpp
*/

#pragma once

#include "IMaterial.hpp"
#include "AMaterial.hpp"
#include "LightConfig.hpp"

namespace raytracer
{
    class HitRecord;
    /**
     * @brief A class that represents a Light material in the raytracer.
     */
    class Light : public AMaterial
    {
        private:
            math::Vector3D _emissionColor;
            double _emissionStrength;
            void buildLight(const LightConfig &config);

        public:
            Light(const LightConfig &config);
            Light(std::unordered_map<std::string, std::string> lightData);
            ~Light() = default;

            std::shared_ptr<IMaterial> cloneWithNewColor(math::Point3D color) const override {
                return std::make_shared<Light>(LightConfig{std::vector<double>{color.x(), color.y(), color.z()}, _emissionStrength});
            }

            std::shared_ptr<IMaterial> clone() const override {
                return std::make_shared<Light>(LightConfig{std::vector<double>{_emissionColor.x, _emissionColor.y, _emissionColor.z}, _emissionStrength});
            }

            math::Vector3D emitted() const override;
            bool scatter(const Ray &ray, const HitRecord &hit, math::Vector3D &attenuation, Ray &scattered, uint &state) const override;
    };
}
