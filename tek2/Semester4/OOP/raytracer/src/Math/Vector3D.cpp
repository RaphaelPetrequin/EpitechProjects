/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Vector3D.cpp
*/

#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace math
{
    /**
     * @brief Constructs a 3D vector with specified x, y, z values.
     */
    Vector3D::Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}

    Vector3D::Vector3D(const Point3D& point) : x(point.coords[0]), y(point.coords[1]), z(point.coords[2]) {}

    /**
     * @brief Returns the Euclidean length (magnitude) of the vector.
     */
    double Vector3D::length() const
    {
        return std::sqrt(x * x + y * y + z * z);
    }

    /**
     * @brief Computes the dot product between this vector and another.
     * @param other The other vector.
     * @return Scalar dot product.
     */
    double Vector3D::dot(const Vector3D& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    /**
     * @brief Returns a unit vector pointing in the same direction.
     * @throws std::runtime_error if the vector has zero length.
     */
    Vector3D Vector3D::normalize() const
    {
        double len = length();

        if (len == 0)
        {
            throw MathException("Cannot normalize a zero-length vector.", HERE);
        }

        return *this / len;
    }

    /**
     * @brief Compute the squared length of the vector.
     * This avoids the cost of a square root, useful for comparisons
     * or bounding checks like inside-sphere tests.
     * @return The squared length (x*x + y*y + z*z).
     */
    double Vector3D::lengthSquared() const
    {
        return x * x + y * y + z * z;
    }

    /**
     * @brief Generates a random 3D vector inside the unit sphere.
     *
     * This function repeatedly samples random points within a cube
     * of side length 2 centered at the origin until it finds one
     * that lies inside the unit sphere (i.e., with squared length < 1).
     *
     * @return A Vector3D representing a random point inside the unit sphere.
     */
    math::Vector3D math::Vector3D::randomInUnitSphere()
    {
        while (true)
        {
            math::Vector3D p = math::Vector3D((double)rand() / RAND_MAX * 2.0 - 1.0, (double)rand() / RAND_MAX * 2.0 - 1.0, (double)rand() / RAND_MAX * 2.0 - 1.0);

            if (p.lengthSquared() >= 1)
            {
                continue;
            }

            return p;
        }
    }

    /**
     * @brief Computes the cross product with another vector.
     * @param other The other vector.
     * @return A new vector perpendicular to both.
     */
    Vector3D Vector3D::cross(const Vector3D& other) const
    {
        return {y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x};
    }

    /**
     * @brief Adds another vector component-wise.
     */
    Vector3D Vector3D::operator+(const Vector3D& other) const
    {
        return {x + other.x, y + other.y, z + other.z};
    }

    /**
     * @brief Adds another vector to this one in-place.
     */
    Vector3D& Vector3D::operator+=(const Vector3D& other)
    {
        x += other.x; y += other.y; z += other.z; return *this;
    }

    /**
     * @brief Subtracts another vector component-wise.
     */
    Vector3D Vector3D::operator-(const Vector3D& other) const
    {
        return {x - other.x, y - other.y, z - other.z};
    }

    /**
     * @brief Subtracts another vector from this one in-place.
     */
    Vector3D& Vector3D::operator-=(const Vector3D& other)
    {
        x -= other.x; y -= other.y; z -= other.z; return *this;
    }

    /**
     * @brief Multiplies another vector component-wise.
     */
    Vector3D Vector3D::operator*(const Vector3D& other) const
    {
        return {x * other.x, y * other.y, z * other.z};
    }

    /**
     * @brief Multiplies another vector with this one in-place, component-wise.
     */
    Vector3D& Vector3D::operator*=(const Vector3D& other)
    {
        x *= other.x; y *= other.y; z *= other.z; return *this;
    }

    /**
     * @brief Divides this vector by another, component-wise.
     */
    Vector3D Vector3D::operator/(const Vector3D& other) const
    {
        return {x / other.x, y / other.y, z / other.z};
    }

    /**
     * @brief Divides this vector by another in-place, component-wise.
     */
    Vector3D& Vector3D::operator/=(const Vector3D& other)
    {
        x /= other.x; y /= other.y; z /= other.z; return *this;
    }

    /**
     * @brief Multiplies this vector by a scalar value.
     */
    Vector3D Vector3D::operator*(double scalar) const
    {
        return {x * scalar, y * scalar, z * scalar};
    }

    /**
     * @brief Multiplies this vector by a scalar value in-place.
     */
    Vector3D& Vector3D::operator*=(double scalar)
    {
        x *= scalar; y *= scalar; z *= scalar;
        return *this;
    }

    /**
     * @brief Divides this vector by a scalar value.
     */
    Vector3D Vector3D::operator/(double scalar) const
    {
        return {x / scalar, y / scalar, z / scalar};
    }

    /**
     * @brief Divides this vector by a scalar value in-place.
     */
    Vector3D& Vector3D::operator/=(double scalar)
    {
        x /= scalar; y /= scalar; z /= scalar; return *this;
    }

    /**
     * @brief Return the negate of the Vector3D.
     */
    Vector3D Vector3D::operator-() const
    {
        return Vector3D(-x, -y, -z);
    }

    /**
     * @brief Mult each values of a Vector3D by a scalar.
     */
    Vector3D operator*(double scalar, const Vector3D& v)
    {
        return Vector3D(v.x * scalar, v.y * scalar, v.z * scalar);
    }

    /**
     * @brief Returns the value of the vector at the specified index.
     *
     * @param index Index of the vector component (0, 1, or 2).
     * @return Value of the vector at the specified index.
     */
    double Vector3D::operator[](int index) const
    {
        switch (index)
        {
            case 0: return x;
            case 1: return y;
            case 2: return z;
            default: throw MathException("Index out of bounds", HERE);
        }
    }

    /**
     * @brief Returns the unit (normalized) vector of the input vector.
     *
     * @param v Input vector.
     * @return Normalized vector in the same direction.
     */
    Vector3D unitVector(Vector3D v)
    {
        return v / v.length();
    }

    /**
     * @brief Computes the dot product of two vectors.
     *
     * @param u First vector.
     * @param v Second vector.
     * @return Scalar dot product result.
     */
    double dot(const Vector3D &u, const Vector3D &v)
    {
        return u.x * v.x + u.y * v.y + u.z * v.z;
    }

    /**
     * @brief Computes the cross product of two vectors.
     *
     * @param v First vector.
     * @param n Second vector.
     * @return A vector perpendicular to both input vectors.
     */
    Vector3D cross(const Vector3D& v, const Vector3D &n)
    {
        return {v.y * n.z - v.z * n.y, v.z * n.x - v.x * n.z, v.x * n.y - v.y * n.x};
    }

    /**
     * @brief Reflects a vector around a normal.
     *
     * @param v Incoming vector.
     * @param n Normal vector.
     * @return Reflected vector.
     */
    Vector3D reflect(const Vector3D &v, const Vector3D &n)
    {
        return v - 2.0f * dot(v, n) * n;
    }

    /**
     * @brief Calculates reflectivity using Schlick's approximation.
     *
     * @param cosine Cosine of the angle between incident ray and normal.
     * @param refractIndex Refractive index.
     * @return Approximated reflectivity coefficient.
     */
    float schlickReflectionAdjust(float cosine, float refractIndex)
    {
        float r0 = (1.0f - refractIndex) / (1.0f + refractIndex);
        r0 = r0 * r0;
        return r0 + (1.0f - r0) * (pow(1.0f - cosine, 5));
    }

    /**
     * @brief Computes the refracted vector using Snell's law.
     *
     * @param v Incident vector.
     * @param n Normal vector.
     * @param niOverNt Ratio of refractive indices.
     * @param refracted Output refracted vector (if possible).
     * @return True if refraction occurs; false if total internal reflection.
     */
    bool refract(const Vector3D &v, const Vector3D &n, float niOverNt, Vector3D &refracted)
    {
        Vector3D uv = unitVector(v);

        float dt = dot(uv, n);
        float discriminant = 1.0f - niOverNt * niOverNt * (1.0f - dt * dt);

        if (discriminant > 0)
        {
            refracted = niOverNt * (uv - n * dt) - n * sqrt(discriminant);
            return true;
        }

        return false;
    }

    /**
     * @brief Generates a random 2D point within a unit disk in the XY plane.
     *
     * @return A random Vector3D point inside the unit disk (z = 0).
     */
    Vector3D randomUnitInDisk(void)
    {
        Vector3D point;

        do
        {
            point = 2.0f * Vector3D(drand48(), drand48(), 0) - Vector3D(1.0f, 1.0f, 0.0f);
        }
        while (dot(point, point) >= 1.0f);

        return point;
    }

    /**
     * @brief Checks whether the vector is close to zero in all components.
     *
     * @return True if the vector is nearly zero; otherwise, false.
     */
    bool Vector3D::nearZero() const
    {
        const double s = 1e-8;

        return (std::fabs(x) < s) && (std::fabs(y) < s) && (std::fabs(z) < s);
    }

    /**
     * @brief Generates a pseudo-random float value in [0, 1) using a custom RNG.
     *
     * @param state Reference to RNG state.
     * @return Random float in [0, 1).
     */
    float randomValue(uint &state)
    {
        state = state * 747796405 + 2891336453;
        uint result = ((state >> ((state >> 28) + 4)) ^ state) * 277803737;
        result = (result >> 22) ^ result;
        return result / 4294967295.0;
    }

    /**
     * @brief Generates a normally-distributed random float using Box-Muller transform.
     *
     * @param state Reference to RNG state.
     * @return Normally-distributed random float.
     */
    float randomValueNormalDistribution(uint &state)
    {
        float theta = 2 * M_PI * randomValue(state);
        float rho = sqrt(-2 * log(randomValue(state)));
        return rho * cos(theta);
    }

    /**
     * @brief Generates a random normalized direction vector using normal distribution.
     *
     * @param state Reference to RNG state.
     * @return A normalized random direction vector.
     */
    Vector3D randomDirection(uint &state)
    {
        float x = randomValueNormalDistribution(state);
        float y = randomValueNormalDistribution(state);
        float z = randomValueNormalDistribution(state);
        Vector3D pointInCube = Vector3D(x, y, z);
        return pointInCube.normalize();
    }

    /**
     * @brief Generates a random direction in the same hemisphere as the given normal.
     *
     * @param normal The surface normal vector.
     * @param state Reference to RNG state.
     * @return A random direction vector in the same hemisphere as the normal.
     */
    Vector3D randomHemisphereDirection(Vector3D normal, uint &state)
    {
        Vector3D direction = randomDirection(state);

        if (dot(direction, normal) < 0)
        {
            return -direction;
        }

        return direction;
    }
}
