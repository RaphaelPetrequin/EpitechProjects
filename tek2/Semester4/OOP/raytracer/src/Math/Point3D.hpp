#pragma once

#include <algorithm>
#include <array>
#include "Vector3D.hpp"
#include "MathExceptions.hpp"

namespace math
{
    class Point3D {
    public:
        std::array<double, 3> coords;
        constexpr double x() const { return coords[0]; }
        constexpr double y() const { return coords[1]; }
        constexpr double z() const { return coords[2]; }

        constexpr Point3D(double x = 0.0, double y = 0.0, double z = 0.0)
            : coords{x, y, z} {}

        inline Point3D operator+(const Vector3D& vec) const {
            return {coords[0] + vec.x, coords[1] + vec.y, coords[2] + vec.z};
        }

        inline Point3D operator-(const Vector3D& vec) const {
            return {coords[0] - vec.x, coords[1] - vec.y, coords[2] - vec.z};
        }

        inline Point3D operator*(const Vector3D& vec) const {
            return {coords[0] * vec.x, coords[1] * vec.y, coords[2] * vec.z};
        }

        inline Point3D operator/(float val) const {
            return {coords[0] / val, coords[1] / val, coords[2] / val};
        }

        inline Vector3D operator-(const Point3D& other) const {
            return {coords[0] - other.coords[0],
                    coords[1] - other.coords[1],
                    coords[2] - other.coords[2]};
        }

        inline Point3D& operator+=(const Point3D& other) {
            coords[0] += other.coords[0];
            coords[1] += other.coords[1];
            coords[2] += other.coords[2];
            return *this;
        }

        inline Point3D min(const Point3D& other) const {
            return {
                std::min(coords[0], other.coords[0]),
                std::min(coords[1], other.coords[1]),
                std::min(coords[2], other.coords[2])
            };
        }

        inline Point3D max(const Point3D& other) const {
            return {
                std::max(coords[0], other.coords[0]),
                std::max(coords[1], other.coords[1]),
                std::max(coords[2], other.coords[2])
            };
        }

        inline double operator[](int index) const {
            if (index < 0 || index > 2)
                throw std::out_of_range("Index out of range in Point3D::operator[]");
            return coords[index];
        }
    };
}
