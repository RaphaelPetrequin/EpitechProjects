/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Formatter
*/

#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <SFML/Graphics.hpp>

#include "Vector3D.hpp"

namespace raytracer
{
    class Formatter
    {
        public:
            static void FormatPPM(std::string const &path, const std::vector<math::Vector3D> &image, int width, int height);
            static void FormatPNG(std::string const &path, const std::vector<math::Vector3D> &image, int width, int height);
            static void FormatJPG(std::string const &path, const std::vector<math::Vector3D> &image, int width, int height);
    };
}