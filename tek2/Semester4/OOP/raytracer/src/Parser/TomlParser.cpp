/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TomlParser
*/

#include "TomlParser.hpp"
#include "StringUtils.hpp"

namespace parser
{
    /**
     * @brief Constructor for TomlParser.
     * @param filePath Path to the file to be parsed.
     */
    TomlParser::TomlParser(const std::string &filePath) : filePath(filePath)
    {
        pastObjectName = "";
        getFileContent();
    }

    /**
     * @brief Parses the TOML file and returns a vector of TomlContent.
     * @param filePath Path to the file to be parsed.
     * @return Vector of TomlContent objects containing parsed data.
     */
    std::vector<TomlParser::TomlContent> TomlParser::ParseFile()
    {
        parseContent();

        if (tomlContents.empty())
        {
            THROW_PARSING_EXCEPTION("No content found in file: " + filePath);
        }

        return tomlContents;
    }

    /**
     * @brief Reads the file content and stores it in fileLines.
     * @param filename Name of the file to be read.
     * @return The file content as a vector of strings.
     */
    void TomlParser::getFileContent()
    {
        std::ifstream file(filePath);
        std::string line;

        if (!file.is_open())
        {
            THROW_PARSING_EXCEPTION("Failed to open file: " + filePath);
        }
        if (!fileLines.empty())
        {
            fileLines.clear();
        }
        while (std::getline(file, line))
        {
            fileLines.push_back(line);
        }
        file.close();
        if (fileLines.empty())
        {
            THROW_PARSING_EXCEPTION("File is empty: " + filePath);
        }
    }

    /**
     * @brief Parses the content of the file and stores it in tomlContents.
     */
    void TomlParser::parseContent()
    {
        std::unordered_map<std::string, std::string> contentMap;
        this->tomlContents.clear();
        for (const auto &line : fileLines)
        {
            if (line.empty())
                continue;
            if (line == "[[end]]")
            {
                addTomlObject(line, contentMap);
                return;
            }
            if (line.find("[[") == 0 && line.find("]]") != std::string::npos)
            {
                addTomlObject(line, contentMap);
                continue;
            }
            if (line.find("=") != std::string::npos)
            {
                std::string contentName = line.substr(0, line.find("="));
                std::string value = line.substr(line.find("=") + 1);
                value = utils::StringUtils::trim(value);
                contentName = utils::StringUtils::trim(contentName);
                if (contentName.empty() || value.empty())
                {
                    THROW_PARSING_EXCEPTION("Invalid content in line: " + line);
                }
                contentMap[contentName] = value;
            }
        }
        addTomlObject("[[end]]", contentMap);
    }

    void TomlParser::addTomlObject(const std::string &line, std::unordered_map<std::string, std::string> &contentMap)
    {
        std::string name = line.substr(2, line.find("]]") - 2);
        if (!contentMap.empty())
        {
            tomlContents.push_back(TomlContent(pastObjectName));
            tomlContents.back().content = contentMap;
            contentMap.clear();
        }
        pastObjectName = name;
        contentMap.clear();
    }
}

