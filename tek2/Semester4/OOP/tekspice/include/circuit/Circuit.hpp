/*
** EPITECH PROJECT, 2024
** Bs_NanoTekSpice
** File description:
** Circuit.hpp
*/

#pragma once

#include "IComponent.hpp"
#include "Type.hpp"
#include <unordered_map>
#include <memory>
#include <string>

namespace nts
{
    class Circuit
    {
        private:
            std::vector<std::unique_ptr<IComponent>> _components;
            type::Link _links;

            void setupLink();

        public:
            Circuit(std::pair<type::Chipset, type::Link> fileValues);
            ~Circuit();

            IComponent *getComponent(const std::string &name) const;

            void simulate(std::size_t tick);

            void computeOutput(std::size_t tick);

            bool setComponentValue(std::string name, int value);

            void display() const;
    };
}
