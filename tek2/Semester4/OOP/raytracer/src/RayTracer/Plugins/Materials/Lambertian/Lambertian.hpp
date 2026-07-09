/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Lambertian.hpp
*/

#pragma once

#include "IMaterial.hpp"
#include "AMaterial.hpp"
#include "LambertianConfig.hpp"

namespace raytracer
{
    class HitRecord;
    /**
     * @brief A class that represents a Lambertian material in the raytracer.
     */
    class Lambertian : public AMaterial
    {
        private:
            math::Vector3D _albedo; ///< The albedo of the Lambertian.
            void buildLambertian(const LambertianConfig &config);

        public:
            Lambertian(std::unordered_map<std::string, std::string> lambertianData);
            Lambertian(LambertianConfig config);
            ~Lambertian() = default;

            std::shared_ptr<IMaterial> cloneWithNewColor(math::Point3D color) const override {
                return std::make_shared<Lambertian>(LambertianConfig{std::vector<double>{color.x(), color.y(), color.z()}});
            }

            std::shared_ptr<IMaterial> clone() const override {
                return std::make_shared<Lambertian>(LambertianConfig{std::vector<double>{_albedo.x, _albedo.y, _albedo.z}});
            }

            bool scatter(const Ray &ray, const HitRecord &hit, math::Vector3D &attenuation, Ray &scattered, uint &state) const override;
    };
}
