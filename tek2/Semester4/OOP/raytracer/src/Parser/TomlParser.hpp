/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** TOmlParser
*/

#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <unordered_map>

#include "TomlParser.hpp"
#include "HittableList.hpp"
#include "ParserExceptions.hpp"

namespace parser
{
    /**
     * @class TomlParser
     * @brief TomlParser class to parse scene files.
     */
    class TomlParser
    {
        public:
            TomlParser(const std::string &filePath);
            ~TomlParser() = default;

            enum TomlType
            {
                STRING,
                INTEGER,
                FLOAT,
                BOOLEAN,
                ARRAY,
                TABLE
            };

            class TomlContent
            {
                public:
                    std::string name;
                    std::unordered_map<std::string, std::string> content;

                TomlContent(const std::string &name)
                    : name(name) {}
            };

            std::vector<TomlContent> ParseFile();

        private:
            std::string filePath;
            std::vector<std::string> fileLines;

            std::string pastObjectName;
            std::vector<TomlContent> tomlContents;
            void parseContent();
            void getFileContent();
            void addTomlObject(const std::string &line, std::unordered_map<std::string, std::string> &content);
    };
}