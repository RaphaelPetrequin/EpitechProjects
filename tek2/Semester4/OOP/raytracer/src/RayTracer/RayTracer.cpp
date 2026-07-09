/*
** EPITECH PROJECT, 2024
** Raytracer
** File description:
** Raytracer.cpp
*/

#include "RayTracer.hpp"
#include <ctime> // for time()
#include <thread>
#include <atomic>
#include <mutex>

namespace raytracer
{
    RayTracer::RayTracer(parser::ArgumentParser::RaytracerConfig &config) : _fileParser(config.sceneFile)
    {
        _scenePath = config.sceneFile;
        _format = config.format;
        _mode = config.mode;
        _outputPath = config.outputFile;

        if (config.sceneFile.empty())
        {
            throw std::runtime_error("No scene file provided.");
        }

        try {
            _scene = _fileParser.getScene();
            _camera = _fileParser.getCamera();
            _imageWidth = _camera.getWidth();
            _imageHeight = _camera.getHeight();
            displayer = display::DisplayFactory::create(_mode, _imageWidth, _imageHeight, _pixels);
            resetFrame();
        } catch (ParserException &e) {
            std::cerr << e.what() << " at " << e.where() << '\n';
            throw;
        } catch (FactoryException &e) {
            std::cerr << e.what() << " at " << e.where() << '\n';
            throw;
        } catch (const std::exception &e) {
            std::cerr << e.what() << '\n';
            throw;
        }
    }

    Vector3D skyGradient(double x, double y, const std::vector<Vector3D> &colors)
    {
        if (colors.size() == 1)
        {
            return colors[0];
        }
        else if (colors.size() == 2)
        {
            return (1.0 - y) * colors[0] + y * colors[1];
        }
        else if (colors.size() == 3)
        {
            Vector3D top = (1.0 - x) * colors[0] + x * colors[1];
            return (1.0 - y) * top + y * colors[2];
        }
        else
        {
            Vector3D top = (1.0 - x) * colors[0] + x * colors[1];
            Vector3D bottom = (1.0 - x) * colors[2] + x * colors[3];
            return (1.0 - y) * top + y * bottom;
        }
    }

    Vector3D RayTracer::rayColor(const Ray& ray, int depth, uint &state)
    {
        HitRecord record;

        if (_scene.hit(ray, 0.001f, __FLT_MAX__, record))
        {
            Ray scattered;
            Vector3D attenuation;

            if (depth < MAX_DEPTH && record.material->scatter(ray, record, attenuation, scattered, state))
            {
                return attenuation * rayColor(scattered, depth + 1, state);
            }
            else
            {
                return record.material->emitted();
            }
        }

        if (_camera.getAmbient() == LightingMode::SKY_LIGHTING)
        {
            Vector3D unitDir = ray.direction.normalize();
            double x = 0.5 * (unitDir.x + 1.0);
            double y = 0.5 * (unitDir.y + 1.0);

            return skyGradient(x, y, _camera.getColors());
        }

        return Vector3D(0, 0, 0);
    }

    /*
        Image is divided into square tiles (tileSize × tileSize).
        Each tile is independently rendered by a worker thread.
        Threads coordinate using std::atomic<int> nextTile to fetch tile indices.
    */
    void RayTracer::renderFrame()
    {
        const int tileSize = 32;
        const int numTilesX = (_imageWidth + tileSize - 1) / tileSize;
        const int numTilesY = (_imageWidth + tileSize - 1) / tileSize;
        const int totalTiles = numTilesX * numTilesY;

        const int numThreads = std::thread::hardware_concurrency();
        std::atomic<int> nextTile(0);
        uint seed = static_cast<uint>(time(nullptr)) + _frames;

        // form of clustering (tile-based rendering) with multithreading
        auto worker = [&](int threadId)
        {
            uint threadSeed = seed + threadId * 1337;

            int tileIndex;
            while ((tileIndex = nextTile.fetch_add(1)) < totalTiles)
            {
                int tileX = tileIndex % numTilesX;
                int tileY = tileIndex / numTilesX;

                int startX = tileX * tileSize;
                int startY = tileY * tileSize;
                int endX = std::min(startX + tileSize, _imageWidth);
                int endY = std::min(startY + tileSize, _imageHeight);

                for (int y = startY; y < endY; ++y)
                {
                    for (int x = startX; x < endX; ++x)
                    {
                        double u = (x + math::randomValue(threadSeed)) / (_imageWidth - 1);
                        double v = (y + math::randomValue(threadSeed)) / (_imageHeight - 1);

                        Ray ray = _camera.ray(u, v);
                        Vector3D newColor = rayColor(ray, 0, threadSeed);

                        int index = y * _imageWidth + x;
                        float weight = 1.0f / (_frames + 1);

                        _accumulated[index] = _accumulated[index] * (1.0f - weight) + newColor * weight;
                    }
                }
            }
        };

        std::vector<std::thread> threads;
        for (int i = 0; i < numThreads; ++i)
        {
            threads.emplace_back(worker, i);
        }

        for (std::thread &thread : threads)
        {
            thread.join();
        }
    }

    void RayTracer::updatePixels()
    {
        for (int i = 0; i < _accumulated.size(); ++i)
        {
            Vector3D color = _accumulated[i];
            color = Vector3D(sqrt(color.x), sqrt(color.y), sqrt(color.z)); // Gamma correction

            _pixels[i * 4 + 0] = static_cast<uint8_t>(std::clamp(color.x, 0.0, 1.0) * 255.99);
            _pixels[i * 4 + 1] = static_cast<uint8_t>(std::clamp(color.y, 0.0, 1.0) * 255.99);
            _pixels[i * 4 + 2] = static_cast<uint8_t>(std::clamp(color.z, 0.0, 1.0) * 255.99);
            _pixels[i * 4 + 3] = 255;
        }
    }

    int RayTracer::Run()
    {
        while (displayer->isOpen())
        {
            if (_fileParser.CheckFileChanged()) {
                _scene = _fileParser.getScene();
                _camera = _fileParser.getCamera();
                _imageWidth = _camera.getWidth();
                _imageHeight = _camera.getHeight();
                resetFrame();
            }

            std::vector<display::IDisplay::RaytracerEvent> events = displayer->processEvents();
            handleEvents(events);
            renderFrame();
            updatePixels();
            displayer->update(_pixels);
            displayer->display();

            _frames++;
        }
        std::cout << "Rendering Manually ended. Total frames: " << _frames << std::endl;

        switch (_format)
        {
            case OutputFormat::PPM:
                Formatter::FormatPPM(_outputPath, _accumulated, _imageWidth, _imageHeight);
                break;
            case OutputFormat::PNG:
                Formatter::FormatPNG(_outputPath, _accumulated, _imageWidth, _imageHeight);
                break;
            case OutputFormat::JPG:
                Formatter::FormatJPG(_outputPath, _accumulated, _imageWidth, _imageHeight);
                break;
            default:
                std::cerr << "Unknown output format.\n";
                return 1;
        }
        return 0;
    }

    void RayTracer::handleEvents(std::vector<display::IDisplay::RaytracerEvent> events)
    {
        for (const auto &event : events)
        {
            if (eventHandlers.find(event) != eventHandlers.end())
            {
                resetFrame();
                eventHandlers.at(event)();
            }
        }
    }

    void RayTracer::resetFrame()
    {
        _frames = 0;
        _pixels.clear();
        _accumulated.clear();
        _pixels = std::vector<uint8_t>(_imageWidth * _imageHeight * 4, 0);
        _accumulated = std::vector<Vector3D>(_imageWidth * _imageHeight, Vector3D(0, 0, 0));
    }
}
