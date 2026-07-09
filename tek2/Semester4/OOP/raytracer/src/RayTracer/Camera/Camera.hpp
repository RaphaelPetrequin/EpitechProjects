/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Camera.hpp
*/

#pragma once

#include <unordered_map>

#include "Ray.hpp"
#include "Rectangle.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"
#include "CameraConfig.hpp"
#include "Types.hpp"

namespace raytracer
{
    class Camera
    {
        public:
            Camera() = default;
            Camera(const std::unordered_map<std::string, std::string> &cameraData);
            Camera(CameraConfig config);

            Camera(const Camera &other);
            Camera &operator=(const Camera &other);
            void initScreenVectors();

            int getWidth() const { return _screenSize.at(0); }
            int getHeight() const { return _screenSize.at(1);}
            void moveVertical(double distance);
            void moveHorizontal(double distance);
            void moveDeep(double distance);
            void rotateVertical(double distance);
            void rotateHorizontal(double distance);
            void rotateDeep(double distance);
            LightingMode getAmbient() const { return _lighting; }

            std::vector<math::Vector3D> getColors() const;
            Ray ray(double u, double v) const;

        private:
            void buildCamera(const CameraConfig &config);
            math::Point3D _origin;
            math::Point3D _dest;
            math::Vector3D _up;
            raytracer::Rectangle3D _screen;
            LightingMode _lighting;

            std::vector<math::Vector3D> _colors;
            double _fov;
            double _focusDist;
            math::Vector3D _u, _v, _w;
            std::vector<int> _screenSize;
            double _lensRadius;
    };
}
