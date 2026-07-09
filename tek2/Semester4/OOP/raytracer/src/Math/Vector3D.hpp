#pragma once

#include <cmath>
#include <iostream>
#include "MathExceptions.hpp"

namespace math
{
    class Point3D;

    /**
     * @class Vector3D
     * @brief A 3D vector class with common vector operations.
     */
    class Vector3D
    {
        public:
            double x;
            double y;
            double z;

            Vector3D() = default;
            Vector3D(double x, double y, double z);
            Vector3D(const Point3D& point); // Constructor that depends on full Point3D class.

            double length() const;
            double dot(const Vector3D& other) const;
            double lengthSquared() const;
            static Vector3D randomInUnitSphere();
            bool nearZero() const;

            Vector3D normalize() const;
            Vector3D cross(const Vector3D& other) const;

            Vector3D operator+(const Vector3D& other) const;
            Vector3D& operator+=(const Vector3D& other);

            Vector3D operator-(const Vector3D& other) const;
            Vector3D& operator-=(const Vector3D& other);

            Vector3D operator*(const Vector3D& other) const;
            Vector3D& operator*=(const Vector3D& other);

            Vector3D operator/(const Vector3D& other) const;
            Vector3D& operator/=(const Vector3D& other);

            Vector3D operator*(double scalar) const;
            Vector3D& operator*=(double scalar);

            Vector3D operator/(double scalar) const;
            Vector3D& operator/=(double scalar);

            Vector3D operator-() const;
            double operator[](int index) const;
    };

    Vector3D operator*(double scalar, const Vector3D& v);

    Vector3D cross(const Vector3D& v, const Vector3D &n);
    double dot(const Vector3D &u, const Vector3D &v);
    Vector3D unitVector(Vector3D v);
    Vector3D reflect(const Vector3D &v, const Vector3D &n);
    bool refract(const Vector3D &v, const Vector3D &n, float niOverNt, Vector3D &refracted);
    float schlickReflectionAdjust(float cosine, float refractIndex);
    Vector3D randomUnitInDisk(void);
    float randomValue(uint &state);
    Vector3D randomDirection(uint &state);
    Vector3D randomHemisphereDirection(Vector3D normal, uint &state);
}
