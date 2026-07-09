/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** WarpSystem.hpp
*/

#pragma once

#include <string>
#include <iostream>

namespace WarpSystem
{
    class QuantumReactor
    {
        public:
            QuantumReactor();
            ~QuantumReactor();
            bool isStable();
            void setStability(bool stability);

        private:
            bool _stability ;
        };

    class Core
    {
        public:
            Core(QuantumReactor *coreReactor);
            ~Core();
            QuantumReactor *checkReactor();

        private:
            QuantumReactor *_coreReactor;
    };
}
