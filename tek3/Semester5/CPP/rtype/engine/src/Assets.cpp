/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Assets.cpp
*/

#include "engine/Assets.hpp"

#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>

namespace
{
    /**
     * Trim whitespace from both ends of a string
     * @paraam s input string
     * @return trimmed string
     */
    static inline std::string trim(std::string s)
    {
        auto notSpace = [](int ch) { return !std::isspace(ch); };
        while (!s.empty() && !notSpace(s.front()))
        {
            s.erase(s.begin());
        }
        while (!s.empty() && !notSpace(s.back()))
        {
            s.pop_back();
        }
        return s;
    }

    /**
     * Parse an integer from a string
     * @param s input string
     * @return true if parsing was successful, false otherwise
     */
    static inline bool parseInt(const std::string& s, int& out)
    {
        try
        {
            out = std::stoi(s);
            return true;
        }
        catch (...)
        {
            return false;
        }
    }

    /**
     * Parse a float from a string
     * @param s input string
     * @return true if parsing was successful, false otherwise
     */
    static inline bool parseFloat(const std::string& s, float& out)
    {
        try
        {
            out = std::stof(s);
            return true;
        }
        catch (...)
        {
            return false;
        }
    }
} // namespace

namespace engine
{
    /**
     * Load a SpriteSheet configuration from a .cfg file
     * @param cfgPath path to the .cfg file
     * @return optional SpriteSheetData, std::nullopt if loading failed
     */
    std::optional<SpriteSheetData> Assets::loadSpriteSheetCfg(const std::string& cfgPath)
    {
        // Don't reload if already loaded
        static std::unordered_map<std::string, SpriteSheetData> cache;
        auto                                                    it = cache.find(cfgPath);
        if (it != cache.end())
        {
            return it->second;
        }

        std::ifstream f(cfgPath);
        if (!f.is_open())
        {
            return std::nullopt;
        }

        SpriteSheetData d{};
        std::string     line;
        while (std::getline(f, line))
        {
            line = trim(line);
            if (line.empty() || line[0] == '#')
            {
                continue;
            }
            auto pos = line.find('=');
            if (pos == std::string::npos)
            {
                continue;
            }
            std::string k = trim(line.substr(0, pos));
            std::string v = trim(line.substr(pos + 1));

            if (k == "image")
            {
                d.image = v;
            }
            else if (k == "imageW")
            {
                parseInt(v, d.imageW);
            }
            else if (k == "imageH")
            {
                parseInt(v, d.imageH);
            }
            else if (k == "cols")
            {
                parseInt(v, d.cols);
            }
            else if (k == "rows")
            {
                parseInt(v, d.rows);
            }
            else if (k == "fps")
            {
                parseFloat(v, d.fps);
            }
            else if (k == "rotation")
            {
                parseFloat(v, d.rotation);
            }
            else if (k == "scale")
            {
                parseFloat(v, d.scale);
            }
            else if (k == "loop")
            {
                d.loop = (v == "1" || v == "true" || v == "yes");
            }
            else if (k == "stopped")
            {
                d.stopped = (v == "1" || v == "true" || v == "yes");
            }
            else if (k == "destroyOnEnd")
            {
                d.destroyOnEnd = (v == "1" || v == "true" || v == "yes");
            }
            else if (k == "layer")
            {
                parseInt(v, d.layer);
            }
            else if (k == "mirror")
            {
                d.mirror = (v == "1" || v == "true" || v == "yes");
            }
        }

        if (d.image.empty() || d.imageW <= 0 || d.imageH <= 0 || d.cols <= 0 || d.rows <= 0)
        {
            return std::nullopt;
        }
        cache[cfgPath] = d;
        return d;
    }

    renderer::TextureHandle Assets::loadTexture(renderer::IRenderer& renderer, const std::string& path)
    {
        return renderer.loadTexture(path);
    }

} // namespace engine
