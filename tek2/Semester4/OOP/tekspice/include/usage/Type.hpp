/*
** EPITECH PROJECT, 2025
** tekspice
** File description:
** Type
*/

#pragma once
#include <string>
#include <tuple>
#include <vector>
#include "ComponentType.hpp"

namespace type
{
    // nts::ComponentType type, std::string name
    using Chipset = std::vector<std::pair<nts::ComponentType,std::string>>;
    // std::string name1, nts::ComponentType type1, int pin1, std::string name2, nts::ComponentType type2, int pin2
    using Link = std::vector<std::tuple<std::string, nts::ComponentType, int, std::string, nts::ComponentType, int>>;
}
