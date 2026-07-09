/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** ComponentFactory.hpp
*/

#pragma once

#include "Components.hpp"

namespace nts
{
    class ComponentFactory
    {
        public:
            static std::unique_ptr<nts::IComponent> createComponent(ComponentType type, const std::string &name);
    };
}
