/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Raytracer.hpp
*/

#include <iostream>
#include <vector>
#include <memory>
#include <limits>
#include <fstream>

#include "IDisplay.hpp"
#include "DisplayFactory.hpp"
#include "HittableFactory.hpp"
#include "Formatter.hpp"
#include "ArgumentParser.hpp"
#include "FileParser.hpp"
#include "Camera.hpp"

#include "Ray.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "HittableList.hpp"

#include "ParserExceptions.hpp"
#include "HittableFactoryException.hpp"

using namespace math;

#define MAX_DEPTH 10

namespace raytracer
{
    /**
     * @class RayTracer
     * @brief The RayTracer class that run the RayTracing program.
     */
    class RayTracer
    {
        private:
            OutputFormat _format;   ///< Output format of the prog (PPM, PNG, JPG)
            DisplayMode _mode;      ///< Librarie used to display (SFML, SDL2, OpenGL)
            HittableList _scene;    ///< Scene to render
            std::string _scenePath; ///< Path to the scene file
            std::string _outputPath;///< Path to save the image
            Camera _camera;        ///< Camera to render the scene
            parser::FileParser _fileParser; ///< File parser to parse the scene file

            std::vector<Vector3D> _accumulated;
            std::vector<uint8_t> _pixels;
            uint _frames = 0;
            int _imageWidth = 0;
            int _imageHeight = 0;

        public:
            RayTracer(parser::ArgumentParser::RaytracerConfig &config);
            int Run();

        private:
            std::shared_ptr<display::IDisplay> displayer;

            Vector3D rayColor(const Ray& ray, int depth, uint &state);
            void renderFrame();
            void updatePixels();
            void resetFrame();

            const std::unordered_map<display::IDisplay::RaytracerEvent, std::function<void()>> eventHandlers = {
                {display::IDisplay::RaytracerEvent::MOVE_X_POS, [this]() { _camera.moveHorizontal(0.1); }},
                {display::IDisplay::RaytracerEvent::MOVE_X_NEG, [this]() { _camera.moveHorizontal(-0.1); }},
                {display::IDisplay::RaytracerEvent::MOVE_Y_POS, [this]() { _camera.moveVertical(0.1); }},
                {display::IDisplay::RaytracerEvent::MOVE_Y_NEG, [this]() { _camera.moveVertical(-0.1); }},
                {display::IDisplay::RaytracerEvent::MOVE_Z_POS, [this]() { _camera.moveDeep(-0.1); }},
                {display::IDisplay::RaytracerEvent::MOVE_Z_NEG, [this]() { _camera.moveDeep(0.1); }},
                {display::IDisplay::RaytracerEvent::ROTATE_X_POS, [this]() { _camera.rotateHorizontal(0.1); }},
                {display::IDisplay::RaytracerEvent::ROTATE_X_NEG, [this]() { _camera.rotateHorizontal(-0.1); }},
                {display::IDisplay::RaytracerEvent::ROTATE_Y_POS, [this]() { _camera.rotateVertical(0.1); }},
                {display::IDisplay::RaytracerEvent::ROTATE_Y_NEG, [this]() { _camera.rotateVertical(-0.1); }},
                {display::IDisplay::RaytracerEvent::ROTATE_Z_POS, [this]() { _camera.rotateDeep(0.1); }},
                {display::IDisplay::RaytracerEvent::ROTATE_Z_NEG, [this]() { _camera.rotateDeep(-0.1); }}
            };

            void handleEvents(std::vector<display::IDisplay::RaytracerEvent> events);
    };
}
