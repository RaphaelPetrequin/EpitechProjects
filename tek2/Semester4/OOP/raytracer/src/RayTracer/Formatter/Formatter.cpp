/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Formatter
*/

#include "Formatter.hpp"

namespace raytracer
{
    void Formatter::FormatPPM(std::string const &path, const std::vector<math::Vector3D> &image, int width, int height)
    {
        std::ofstream outputFile(path, std::ios::binary);

        outputFile << "P3\n" << width << " " << height << "\n255\n";

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                int index = y * width + x;
                math::Vector3D color = image[index];

                // Apply gamma correction
                color = math::Vector3D(
                    sqrt(std::clamp(color.x, 0.0, 1.0)),
                    sqrt(std::clamp(color.y, 0.0, 1.0)),
                    sqrt(std::clamp(color.z, 0.0, 1.0))
                );

                int r = static_cast<int>(255.99f * color.x);
                int g = static_cast<int>(255.99f * color.y);
                int b = static_cast<int>(255.99f * color.z);

                outputFile << r << " " << g << " " << b << "\n";
            }
        }
        outputFile.close();
    }

    void Formatter::FormatPNG(std::string const &path, const std::vector<math::Vector3D> &image, int width, int height)
    {
        sf::Image img;
        img.create(width, height);

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                int index = y * width + x;
                math::Vector3D color = image[index];

                color = math::Vector3D(
                    sqrt(std::clamp(color.x, 0.0, 1.0)),
                    sqrt(std::clamp(color.y, 0.0, 1.0)),
                    sqrt(std::clamp(color.z, 0.0, 1.0))
                );

                sf::Color sfColor(
                    static_cast<sf::Uint8>(255.99f * color.x),
                    static_cast<sf::Uint8>(255.99f * color.y),
                    static_cast<sf::Uint8>(255.99f * color.z)
                );
                img.setPixel(x, y, sfColor);
            }
        }
        img.saveToFile(path);
    }

    void Formatter::FormatJPG(std::string const &path, const std::vector<math::Vector3D> &image, int width, int height)
    {
        // They use the same code, only the file extension is different
        FormatPNG(path, image, width, height);
    }
}