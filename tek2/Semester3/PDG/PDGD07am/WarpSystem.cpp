/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07am-raphael.petrequin
** File description:
** WarpSystem.cpp
*/

#include "WarpSystem.hpp"

namespace WarpSystem {
        QuantumReactor::QuantumReactor() : _stability (true) {}

        QuantumReactor::~QuantumReactor() {}

        bool QuantumReactor::isStable()
        {
            return _stability;
        }

        void QuantumReactor::setStability(bool stability)
        {
            _stability = stability;
        }

        Core::Core(QuantumReactor* coreReactor) : _coreReactor(coreReactor) {}

        Core::~Core() {}

        QuantumReactor* Core::checkReactor()
        {
            return _coreReactor;
        }
}
