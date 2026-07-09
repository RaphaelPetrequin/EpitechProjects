/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Camera.cpp
*/

#include "Camera.hpp"
#include "StringUtils.hpp"
#include "MapUtils.hpp"
#include <cmath>
#include <cstdlib>

namespace raytracer
{
    Camera::Camera(const std::unordered_map<std::string, std::string> &cameraData)
    {
        buildCamera(CameraConfig::fromMap(cameraData));
    }

    Camera::Camera(CameraConfig config)
    {
        buildCamera(config);
    }

    void Camera::buildCamera(const CameraConfig &config)
    {
        _origin     = config.from;
        _dest       = config.at;
        _screenSize = config.size;
        _lensRadius = config.aperture / 2.0;
        _lighting   = config.lighting;
        _colors     = config.colors;
        _fov        = config.fov;
        _focusDist  = config.focusDist;
        _up         = config.up;
        
        std::cout << "Camera size: " << _screenSize[0] << "x" << _screenSize[1] << std::endl;
        std::cout << "Camera fov: " << _fov << std::endl;
        std::cout << "Camera aperture: " << _lensRadius << std::endl;
        std::cout << "Camera focus distance: " << _focusDist << std::endl;
        std::cout << "Camera lighting: " << _lighting << std::endl;

        // Basis vectors
        initScreenVectors();
    }

    Ray Camera::ray(double s, double t) const
    {
        math::Vector3D rd = _lensRadius * math::randomUnitInDisk();
        math::Vector3D offset = _u * rd.x + _v * rd.y;

        math::Point3D screenPoint = _screen.pointAt(s, t);
        return Ray(_origin + offset, screenPoint - _origin - offset);
    }

    void Camera::initScreenVectors()
    {
        double aspectRatio =_screenSize[0] / _screenSize[1];
        double theta = (_fov + 180) * M_PI / 180.0;
        double halfHeight = std::tan(theta / 2.0);
        double halfWidth = aspectRatio * halfHeight;

        _w = unitVector(_origin - _dest);   // backward
        _u = unitVector(cross(_up, _w));    // right
        _v = cross(_w, _u);                 // up

        // Viewport dimensions
        math::Vector3D horizontal = 2.0 * halfWidth * _focusDist * _u;
        math::Vector3D vertical = 2.0 * halfHeight * _focusDist * _v;

        math::Point3D lowerLeftCorner = _origin - horizontal / 2 - vertical / 2 - _focusDist * _w;

        _screen = raytracer::Rectangle3D(lowerLeftCorner, horizontal, vertical);
    }

    Camera::Camera(const Camera& other)
        : _origin(other._origin),
          _screen(other._screen),
          _dest(other._dest),
          _fov(other._fov),
          _up(other._up),
          _u(other._u),
          _v(other._v),
          _w(other._w),
          _focusDist(other._focusDist),
          _screenSize(other._screenSize),
          _lensRadius(other._lensRadius),
          _lighting(other._lighting),
          _colors(other._colors) {}

    Camera& Camera::operator=(const Camera& other)
    {
        if (this != &other)
        {
            _origin = other._origin;
            _screen = other._screen;
            _dest = other._dest;
            _fov = other._fov;
            _up = other._up;
            _u = other._u;
            _v = other._v;
            _w = other._w;
            _focusDist = other._focusDist;
            _screenSize = other._screenSize;
            _lensRadius = other._lensRadius;
            _lighting = other._lighting;
            _colors = other._colors;
        }
        return *this;
    }

    std::vector<math::Vector3D> Camera::getColors() const
    {
        return _colors;
    }

    void Camera::moveVertical(double distance)
    {
        _origin.coords[1] += distance;
        _dest.coords[1] += distance;

        initScreenVectors();
    }

    void Camera::moveHorizontal(double distance)
    {
        _origin.coords[0] += distance;
        _dest.coords[0] += distance;

        initScreenVectors();
    }

    void Camera::rotateVertical(double distance)
    {
        _origin.coords[1] += distance;

        initScreenVectors();
    }

    void Camera::rotateHorizontal(double distance)
    {
        _origin.coords[0] += distance;

        initScreenVectors();
    }

    void Camera::moveDeep(double distance)
    {
        _origin.coords[2] += distance;
        _dest.coords[2] += distance;

        initScreenVectors();
    }

    void Camera::rotateDeep(double distance)
    {
        _origin.coords[2] += distance;

        initScreenVectors();
    }
}
