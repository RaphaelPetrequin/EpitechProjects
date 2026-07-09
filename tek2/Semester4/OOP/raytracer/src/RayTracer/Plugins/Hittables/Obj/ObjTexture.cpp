/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** ObjTexture
*/

#include "ObjTexture.hpp"

#include <map>
#include <cmath>

namespace raytracer
{
    ObjTexture::ObjTexture(std::string path)
    {
        if (!loadTexture(path)) {
            load = false;
        } else {
            load = true;
        }
    }

    bool ObjTexture::loadTexture(const std::string& path)
    {
        sf::Image image;
        if (!image.loadFromFile(path)) {
            return false;
        }
        width = image.getSize().x;
        height = image.getSize().y;
        pixels.resize(width * height);
        for (unsigned y = 0; y < height; ++y) {
            for (unsigned x = 0; x < width; ++x) {
                sf::Color color = image.getPixel(x, y);
                pixels[y * width + x] = math::Point3D(
                    static_cast<double>(color.r) / 255.0,
                    static_cast<double>(color.g) / 255.0,
                    static_cast<double>(color.b) / 255.0
                );
            }
        }
        return true;
    }

    math::Point3D ObjTexture::getPixel(unsigned x, unsigned y, math::Point3D defaultColor) const
    {
        if (x >= width || y >= height) {
            return defaultColor;
        }
        return pixels[y * width + x];
    }
    
    bool pointInTriangle(double px, double py,
                         double x1, double y1,
                         double x2, double y2,
                         double x3, double y3)
    {
        // Using barycentric technique
        double denominator = ((y2 - y3)*(x1 - x3) + (x3 - x2)*(y1 - y3));
        double a = ((y2 - y3)*(px - x3) + (x3 - x2)*(py - y3)) / denominator;
        double b = ((y3 - y1)*(px - x3) + (x1 - x3)*(py - y3)) / denominator;
        double c = 1.0 - a - b;
        return (a >= 0) && (b >= 0) && (c >= 0);
    }
    
    math::Point3D ObjTexture::getFrequentColor(std::pair<double, double> uv1,
                                              std::pair<double, double> uv2,
                                              std::pair<double, double> uv3) const
    {
        unsigned x1 = static_cast<unsigned>(uv1.first * width);
        unsigned y1 = static_cast<unsigned>(uv1.second * height);
        unsigned x2 = static_cast<unsigned>(uv2.first * width);
        unsigned y2 = static_cast<unsigned>(uv2.second * height);
        unsigned x3 = static_cast<unsigned>(uv3.first * width);
        unsigned y3 = static_cast<unsigned>(uv3.second * height);
        unsigned minX = std::min({x1, x2, x3});
        unsigned maxX = std::max({x1, x2, x3});
        unsigned minY = std::min({y1, y2, y3});
        unsigned maxY = std::max({y1, y2, y3});
    
        std::map<std::tuple<int, int, int>, int> colorFrequency;
    
        for (unsigned y = minY; y <= maxY; ++y) {
            for (unsigned x = minX; x <= maxX; ++x) {
                if (pointInTriangle(x, y, x1, y1, x2, y2, x3, y3)) {
                    math::Point3D pixelColor = getPixel(x, y, math::Point3D(0.0, 0.0, 0.0));
    
                    // Round color components to nearest int in [0,255] (assuming colors are normalized [0,1])
                    int r = static_cast<int>(std::round(pixelColor.x() * 255));
                    int g = static_cast<int>(std::round(pixelColor.y() * 255));
                    int b = static_cast<int>(std::round(pixelColor.z() * 255));
    
                    std::tuple<int, int, int> key = std::make_tuple(r, g, b);
                    colorFrequency[key]++;
                }
            }
        }
    
        int totalCount = 0;
        int maxCount = 0;
        std::tuple<int, int, int> mostFrequentColor = std::make_tuple(0, 0, 0);
        int totalR = 0, totalG = 0, totalB = 0;
    
        for (const auto& [color, count] : colorFrequency) {
            totalCount += count;
            totalR += std::get<0>(color) * count;
            totalG += std::get<1>(color) * count;
            totalB += std::get<2>(color) * count;
            if (count > maxCount) {
                maxCount = count;
                mostFrequentColor = color;
            }
        }

        std::tuple<int, int, int> meanColor = mostFrequentColor;
        if (totalCount != 0) {
            meanColor = std::make_tuple(totalR / totalCount, totalG / totalCount, totalB / totalCount);
        } 
        return math::Point3D(
            std::get<0>(meanColor) / 255.0,
            std::get<1>(meanColor) / 255.0,
            std::get<2>(meanColor) / 255.0
        );
    }
    
}