/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** ArgumentParser.cpp
*/

#include <string>
#include <cstring>
#include <stdexcept>
#include <unordered_map>
#include "ArgumentParser.hpp"
#include "ParserExceptions.hpp"

namespace parser
{
    static const std::string OUTPUTFORMATSTRRING = "outputFormat";
    static const std::string DISPLAYMODESTRING = "displayMode";
    static const std::string SCENEFILESTRING = "sceneFile";
    static const std::string OUTPUTFILESTRING = "outputFile";

    static std::unordered_map<std::string, OutputFormat> outputFormatMap = {
        {"ppm", OutputFormat::PPM},
        {"png", OutputFormat::PNG},
        {"jpg", OutputFormat::JPG}
    };

    static std::unordered_map<std::string, DisplayMode> displayModeMap = {
        {"none", DisplayMode::NONE},
        {"sfml", DisplayMode::SFML},
        {"sdl2", DisplayMode::SDL2},
        {"opengl", DisplayMode::OPENGL}
    };

    static std::unordered_map<std::string, std::string> paramNames = {
        {"-o", OUTPUTFORMATSTRRING},
        {"-m", DISPLAYMODESTRING},
        {"-c", SCENEFILESTRING},
        {"-f", OUTPUTFILESTRING}
    };

    int ArgumentParser::checkParam(int argc, char *argv[], int i, std::unordered_map<std::string, std::string> &configMap)
    {
        for (const auto &param : paramNames)
        {
            if (strcmp(argv[i], param.first.c_str()) == 0)
            {
                if (i + 1 >= argc)
                {
                    THROW_PARSING_EXCEPTION("Missing value for parameter: " + param.first);
                }
                if (configMap.find(param.second) != configMap.end())
                {
                    THROW_PARSING_EXCEPTION("Multiple values for parameter: " + param.first);
                }

                configMap[param.second] = argv[i + 1];

                return 1;
            }
        }
        if (configMap.find(SCENEFILESTRING) == configMap.end())
        {
            configMap[SCENEFILESTRING] = argv[i];
        }
        else
        {
            THROW_PARSING_EXCEPTION("Multiple scene files provided");
        }
        return 0;
    }

    /**
     * @brief Parses the configuration from the command-line arguments.
     *
     * This function looks for the "-c" flag starting from argv[2] and checks
     * the following argument to determine the scene file.
     * @param argc The count of command-line arguments.
     * @param argv The array of command-line arguments.
     * @return RaytracerConfig The parsed configuration containing output format, display mode, and scene file.
     * @throws ArgumentParserException If an invalid scene file is provided.
     */
    ArgumentParser::RaytracerConfig ArgumentParser::ParseConfig(int argc, char **argv)
    {
        std::unordered_map<std::string, std::string> configMap;

        for (int i = 1; i < argc; i++)
        {
            i += checkParam(argc, argv, i, configMap);
        }

        if (configMap.find(OUTPUTFORMATSTRRING) == configMap.end())
        {
            configMap[OUTPUTFORMATSTRRING] = "ppm";
        }
        if (configMap.find(DISPLAYMODESTRING) == configMap.end())
        {
            configMap[DISPLAYMODESTRING] = "sfml";
        }
        if (configMap.find(OUTPUTFILESTRING) == configMap.end())
        {
            configMap[OUTPUTFILESTRING] = "temp." + configMap[OUTPUTFORMATSTRRING];
        }
        if (configMap.find(SCENEFILESTRING) == configMap.end())
        {
            THROW_PARSING_EXCEPTION("No scene file provided");
        }

        FILE *file = fopen(configMap[SCENEFILESTRING].c_str(), "r");

        if (file == nullptr)
        {
            THROW_PARSING_EXCEPTION("Invalid scene file");
        }

        fclose(file);

        try
        {
            RaytracerConfig config(
                outputFormatMap[configMap[OUTPUTFORMATSTRRING]],
                displayModeMap[configMap[DISPLAYMODESTRING]],
                configMap[SCENEFILESTRING],
                configMap[OUTPUTFILESTRING]
            );
            return config;
        }
        catch(const std::exception& e)
        {
            THROW_PARSING_EXCEPTION("Invalid output format or display mode");
        }
    }
}
