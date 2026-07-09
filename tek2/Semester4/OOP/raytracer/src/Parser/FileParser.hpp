/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** FileParser
*/

#pragma once

#include <iostream>
#include <string>
#include <optional>
#include <sys/stat.h>

#include "HittableList.hpp"
#include "TomlParser.hpp"
#include "Camera.hpp"
#include "HittableFactory.hpp"

namespace parser
{

    /**
     * @class FileParser
     * @brief FileParser class to parse scene files.
     */
    class FileParser
    {
        public:
            FileParser(const std::string &filePath);
            ~FileParser() = default;

            raytracer::Camera getCamera();
            raytracer::HittableList getScene();
            bool CheckFileChanged();
        private:
            std::string filePath;
            time_t lastModified;

            std::vector<TomlParser::TomlContent> contents; //< Parsed contents from the file
            raytracer::HittableList hittableList;          //< HittableList object to store parsed objects
            std::optional<raytracer::Camera> camera;       //< Camera object to store parsed camera data

            void parseFile();
    };
}