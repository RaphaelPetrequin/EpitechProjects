/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ObjTexture
*/

#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <unordered_map>
#include <iostream>

#include "Point3D.hpp"

namespace raytracer
{
    class ObjTexture {
        public:
            ObjTexture() = default;
            ObjTexture(std::string path);
            unsigned width;
            unsigned height;
            bool isLoaded() const { return load; }
            math::Point3D getFrequentColor(std::pair<double, double> uv1, std::pair<double, double> uv2, std::pair<double, double> uv3) const;

        private:
            bool load = false;
            std::vector<math::Point3D> pixels;
            bool loadTexture(const std::string& path);

            math::Point3D getPixel(unsigned x, unsigned y, math::Point3D defaultColor) const;
    };
}