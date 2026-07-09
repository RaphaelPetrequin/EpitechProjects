/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** FruitFactory.hpp
*/

#pragma once

#include <string>
#include <unordered_map>
#include "IFruit.hpp"

class FruitFactory {
        private:
        std::unordered_map<std::string, IFruit*> fruits;

        public:
        ~FruitFactory() {
            for (auto& entry : fruits) {
                delete entry.second;
            }
        }

        void registerFruit(IFruit* fruit) {
            if (fruit) {
                std::string name = fruit->getName();
                auto it = fruits.find(name);
                if (it != fruits.end()) {
                    delete it->second;
                }
                fruits[name] = fruit;
            }
        }

        void unregisterFruit(const std::string& name) {
            auto it = fruits.find(name);
            if (it != fruits.end()) {
                delete it->second;
                fruits.erase(it);
            }
        }

        IFruit* createFruit(const std::string& name) const {
            auto it = fruits.find(name);
            if (it != fruits.end()) {
                return it->second->clone();
            }
            return nullptr;
        }
};
