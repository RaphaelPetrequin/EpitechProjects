/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** FileParser
*/

#include "FileParser.hpp"
#include "HittableList.hpp"

namespace parser
{
    /**
     * @brief Constructor for FileParser.
     * @param filePath Path to the file to be parsed.
     */
    FileParser::FileParser(const ::std::string &filePath) : filePath(filePath)
    {
        hittableList = raytracer::HittableList();
        struct stat fileStat;

        if (stat(filePath.c_str(), &fileStat) == 0)
        {
            lastModified = fileStat.st_mtime;
        }
        TomlParser tomlParser(filePath);
        contents = tomlParser.ParseFile();

        this->parseFile();
    }

    /**
     * @brief Parses the file and store elements in the HittableList and Camera.
     */
    void FileParser::parseFile()
    {
        raytracer::HittableFactory::instance().initPlugins();
        for (const auto &content : contents)
        {
            if (content.name == "camera")
            {
                raytracer::Camera cam = raytracer::Camera(content.content);
                camera = cam;
                continue;
            }
            hittableList.add(raytracer::HittableFactory::instance().fromMap(content.content, content.name));
        }
        return;
    }

    /**
     * @brief Returns the HittableList object.
     * @return HittableList object.
     */
    raytracer::HittableList FileParser::getScene()
    {
        std::cout << "Parsed " << contents.size() << " objects from file: " << filePath << std::endl;
        if (hittableList.empty())
        {
            throw std::runtime_error("No hittable objects found!");
        }
        return hittableList;
    }

    /**
     * @brief Returns the Camera object.
     * @return Camera object.
     */
    raytracer::Camera FileParser::getCamera()
    {
        if (!camera.has_value())
        {
            throw std::runtime_error("Camera not initialized!");
        }
        return *camera;
    }

    bool FileParser::CheckFileChanged()
    {
        struct stat fileStat;
        if (stat(filePath.c_str(), &fileStat) == 0)
        {
            time_t lastFileModified = fileStat.st_mtime;
            if (lastFileModified > lastModified) {
                lastModified = lastFileModified;
                std::cout << "File changed, reloading..." << std::endl;
                TomlParser tomlParser(filePath);
                contents.clear();
                hittableList.clear();
                contents = tomlParser.ParseFile();
                parseFile();
                return true;
            } else {
                return false;
            }
        }
        return 0;
    }
}