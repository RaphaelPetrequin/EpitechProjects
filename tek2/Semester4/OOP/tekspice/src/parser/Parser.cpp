/*
** EPITECH PROJECT, 2025
** tekspice
** File description:
** Parser
*/

#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include "Parser.hpp"
#include "ParserExceptions.hpp"
#include "ComponentType.hpp"

namespace parser
{
    void Parser::print_after_parser(type::Chipset &chipsets, type::Link &links)
    {
        std::cout << ".chipsets:\n";

        for (const auto& chipset : chipsets)
        {
            std::cout << chipset.first << " " << chipset.second << "\n";
        }

        std::cout << ".links:\n";

        for (const auto &link : links)
        {
            std::cout << std::get<0>(link) << ":" << std::get<2>(link) << " " << std::get<3>(link) << ":" << std::get<5>(link) << "\n";
            std::cout << std::get<1>(link) << " " << std::get<4>(link) << "\n";
        }
    }

    // Removes comments from a line (everything after `#`)
    void Parser::remove_comments(std::string &line)
    {
        size_t pos = line.find('#');

        if (pos != std::string::npos)
        {
            line = line.substr(0, pos);
        }
    }

    // Trims leading and trailing spaces/tabs
    void Parser::trim(std::string &line)
    {
        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);
    }

    // Ensures there is only one .chipsets: and one .links:
    void Parser::validate_section(const std::string &line, bool &foundChipsets, bool &foundLinks)
    {
        if (line == ".chipsets:")
        {
            if (foundChipsets)
            {
                throw ParsingException("Multiple .chipsets: sections found", here);
            }

            foundChipsets = true;
        }
        else if (line == ".links:")
        {
            if (foundLinks)
            {
                throw ParsingException("Multiple .links: sections found", here);
            }

            foundLinks = true;
        }
    }

    // Reads and cleans the file
    void Parser::clean_file(const std::string fileName, std::string &buffer)
    {
        bool foundChipsets = false; bool foundLinks = false;

        std::ifstream file(fileName);

        if (!file.is_open())
        {
            throw ParsingException("No such file " + fileName, here);
        }

        std::ostringstream content;
        std::string line;

        while (std::getline(file, line))
        {
            remove_comments(line);
            trim(line);

            if (line.empty())
            {
                continue;
            }

            validate_section(line, foundChipsets, foundLinks);
            content << line << "\n";
        }

        if (!foundChipsets || !foundLinks)
        {
            throw ParsingException("Missing .chipsets: or .links: section in ", here);
        }

        buffer = content.str();
    }

    void Parser::parse_chipset(std::istringstream &stream, type::Chipset &chipsets)
    {
        std::string line, name, type_str;
        bool parsing_chipsets = false;

        while (std::getline(stream, line))
        {
            remove_comments(line);
            trim(line);

            if (line.empty())
            {
                continue;
            }

            if (line == ".chipsets:")
            {
                parsing_chipsets = true;
                continue;
            }

            if (line == ".links:")
            {
                parsing_chipsets = false;
            }

            if (parsing_chipsets && !line.empty())
            {
                std::istringstream ss(line);

                if (!(ss >> type_str >> name))
                {
                    throw ParsingException("Invalid chipset format: " + line, here);
                }

                nts::ComponentType type = nts::string_to_component_type(type_str);
                if (type == nts::CT_UNDEFINED)
                {
                    throw ParsingException("Invalid chipset: " + line, here);
                }

                auto it = std::find_if(chipsets.begin(), chipsets.end(),
                [&name](const auto &chip) { return chip.second == name; });

                if (it != chipsets.end())
                {
                    throw ParsingException("Duplicate chipset name: " + name, here);
                }

                chipsets.push_back({type, name});
            }
        }
    }

    void Parser::parse_link(std::istringstream &stream, type::Link &links, type::Chipset &chipsets)
    {
        std::string line;
        bool parsing_links = false;

        while (std::getline(stream, line))
        {
            remove_comments(line);
            trim(line);

            if (line.empty())
            {
                continue;
            }

            if (line == ".links:")
            {
                parsing_links = true;
                continue;
            }

            if (line == ".chipsets:")
            {
                parsing_links = false;
            }

            if (parsing_links)
            {
                std::istringstream ss(line);
                std::string part1, part2;

                if (!(ss >> part1 >> part2))
                {
                    throw ParsingException("Invalid link format: " + line, here);
                }

                auto find_chip_type = [&](const std::string &chip_name) -> nts::ComponentType
                {
                    auto it = std::find_if(chipsets.begin(), chipsets.end(),
                    [&](const auto& pair) { return pair.second == chip_name; });

                    if (it != chipsets.end())
                    {
                        return it->first;
                    }

                    throw ParsingException("Chip not found: " + chip_name, here);
                };

                auto parse_chip_pin = [&](const std::string &part) -> std::tuple<std::string, nts::ComponentType, int>
                {
                    size_t colonPos = part.find(':');

                    if (colonPos == std::string::npos)
                    {
                        throw ParsingException("Missing ':' in link definition: " + part, here);
                    }

                    std::string chip_name = part.substr(0, colonPos);
                    nts::ComponentType chip_type = find_chip_type(chip_name);

                    if (!isdigit(part[colonPos + 1]))
                    {
                        throw ParsingException("Invalid pin format in: " + part, here);
                    }

                    int pin = std::stoi(part.substr(colonPos + 1));

                    return {chip_name, chip_type, pin};
                };

                auto [chip1, type1, pin1] = parse_chip_pin(part1);
                auto [chip2, type2, pin2] = parse_chip_pin(part2);

                links.emplace_back(chip1, type1, pin1, chip2, type2, pin2);
            }
        }
    }

    // Stub function for parsing logic
    std::pair<type::Chipset, type::Link> Parser::parser(const std::string fileName)
    {
        try
        {
            std::string buffer;
            clean_file(fileName, buffer);

            std::istringstream stream(buffer);
            type::Chipset chipsets;
            type::Link links;

            parse_chipset(stream, chipsets);

            if (chipsets.empty())
            {
                throw ParsingException("Missing .chipsets: section!", here);
            }

            stream.clear();
            stream.seekg(0, std::ios::beg);

            parse_link(stream, links, chipsets);

            return {chipsets, links};
        }
        catch(const ParsingException& e)
        {
            std::cerr << e.what() << std::endl << e.where() << '\n';
            _Exit(84);
        }

        return {};
    }
}
