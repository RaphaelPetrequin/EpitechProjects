/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Dielectric.hpp
*/

#pragma once

#include "IMaterial.hpp"
#include "AMaterial.hpp"
#include "DieleticConfig.hpp"

namespace raytracer
{
    class HitRecord;
    /**
     * @brief A class that represents a Dielectric material in the raytracer.
     */
    class Dielectric : public AMaterial
    {
        private:
            float _refractIndex; ///< The refract index of the Dielectric.
            void buildDielectric(const DielectricConfig &config) {
                _refractIndex = config.refractIndex;
            }

        public:
            Dielectric(std::unordered_map<std::string, std::string> dielectricData);
            Dielectric(const DielectricConfig &config);
            ~Dielectric() = default;

            std::shared_ptr<IMaterial> cloneWithNewColor(math::Point3D) const override {
                return std::make_shared<Dielectric>(DielectricConfig{_refractIndex});
            }

            std::shared_ptr<IMaterial> clone() const override {
                return std::make_shared<Dielectric>(DielectricConfig{_refractIndex});
            }
            
            bool scatter(const Ray &ray, const HitRecord &hit, math::Vector3D &attenuation, Ray &scattered, uint &state) const override;
    };
}
