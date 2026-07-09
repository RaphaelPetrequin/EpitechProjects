/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Types.hpp
*/

#pragma once

/**
 * @enum DisplayMode
 * @brief Enumeration of every possible display mode of the RayTracer.
 */
enum DisplayMode
{
    NONE,
    SFML,
    SDL2,
    OPENGL
};

/**
 * @enum OutputFormat
 * @brief Enumeration of every possible output format of the RayTracer.
 */
enum OutputFormat
{
    PPM,
    PNG,
    JPG
};

/**
 * @enum LightingMode
 * @brief Enumeration of every possible lighting mode of the RayTracer.
 */
enum LightingMode
{
    NONE_LIGHTING,
    SKY_LIGHTING,
};

