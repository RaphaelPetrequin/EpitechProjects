/*
** EPITECH PROJECT, 2025
** tekspice
** File description:
** parser
*/

#pragma once

#include <iostream>
#include "Type.hpp"

namespace parser
{
    class Parser
    {
        private:
            static void remove_comments(std::string &line);
            static void trim(std::string &line);
            static void validate_section(const std::string &line, bool &foundChipsets, bool &foundLinks);
            static void clean_file(const std::string fileName, std::string &buffer);
            static void parse_chipset(std::istringstream &stream, type::Chipset &chipsets);
            static void parse_link(std::istringstream &stream, type::Link &links, type::Chipset &chipsets);

        public:
            static std::pair<type::Chipset, type::Link> parser(const std::string fileName);
            static void print_after_parser(type::Chipset &chipsets, type::Link &links);

    };
}
