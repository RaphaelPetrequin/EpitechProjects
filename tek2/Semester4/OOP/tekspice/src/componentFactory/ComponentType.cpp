/*
** EPITECH PROJECT, 2025
** tekspice
** File description:
** ComponentType
*/

#include "ComponentType.hpp"
#include <iostream>
#include <vector>

namespace nts
{
    static const std::vector<std::pair<std::string, ComponentType>> component_map =
    {
        {"input", CT_INPUT}, {"output", CT_OUTPUT}, {"true", CT_TRUE}, {"false", CT_FALSE}, {"clock", CT_CLOCK},
        {"and", CT_AND}, {"or", CT_OR}, {"xor", CT_XOR}, {"not", CT_NOT}, {"logger", CT_LOGER},
        {"2716", CT_2716}, {"4001", CT_4001}, {"4008", CT_4008}, {"4011", CT_4011}, {"4013", CT_4013},
        {"4017", CT_4017}, {"4030", CT_4030}, {"4040", CT_4040}, {"4069", CT_4069}, {"4071", CT_4071},
        {"4081", CT_4081}, {"4094", CT_4094}, {"4512", CT_4512}, {"4514", CT_4514}, {"4801", CT_4801}
    };

    ComponentType string_to_component_type(const std::string &str)
    {
        for (const auto &entry : component_map) {
            if (entry.first == str) {
                return entry.second;
            }
        }
        return CT_UNDEFINED;
    }
}
