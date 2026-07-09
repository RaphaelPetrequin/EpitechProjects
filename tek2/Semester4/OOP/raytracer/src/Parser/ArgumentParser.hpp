/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ArgumentParser.hpp
*/

#pragma once

#include <iostream>
#include "Types.hpp"

namespace parser
{
    /**
     * @class ArgumentParser
     * @brief ArgumentParser class to parse parameters and scenes files.
     */
    class ArgumentParser
    {
        private:
            static int checkParam(int argc, char *argv[], int i, std::unordered_map<std::string, std::string> &configMap);

        public:
            class RaytracerConfig
            {
                public:
                    RaytracerConfig() : format(PPM), mode(NONE), sceneFile(""), outputFile("temp.ppm") {}
                    RaytracerConfig(OutputFormat format, DisplayMode mode, std::string sceneFile, std::string outputFile)
                        : format(format), mode(mode), sceneFile(sceneFile), outputFile(outputFile) {}
                    OutputFormat format;
                    DisplayMode mode;
                    std::string sceneFile;
                    std::string outputFile;
            };

            static RaytracerConfig ParseConfig(int argc, char **argv);
    };
}
