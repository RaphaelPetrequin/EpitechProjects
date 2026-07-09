/*
** EPITECH PROJECT, 2024
** Raytracer_Bootstrap
** File description:
** Main.cpp
*/

#include "RayTracer.hpp"
#include "ParserExceptions.hpp"
#include "Types.hpp"
#include "ArgumentParser.hpp"
#include "FileParser.hpp"

int main(int argc, char *argv[])
{
    if (argc < 2 or argv[1] == "-h" or argv[1] == "--help")
    {
        std::cerr << "Usage: " << argv[0] << " -c <scene_file> [-o <output_format>] [-m <display_mode>] [-f <output_file>]\n";
        return 0;
    }
    try
    {
        auto config = parser::ArgumentParser::ParseConfig(argc, argv);
        if (config.sceneFile.empty())
        {
            std::cerr << "No scene file provided.\n";
            return 84;
        }
        raytracer::RayTracer raytracer(config);
        raytracer.Run();
    }
    catch(const ParserException& e)
    {
        std::cerr << e.what() << " at " << e.where() << '\n';
        return 84;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n'; return 84;
    }
}
