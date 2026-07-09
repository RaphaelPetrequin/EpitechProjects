/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** Krell.hpp
*/

#pragma once

#include <string>
#include <array>
#include <memory>
#include "Enums.hpp"
#include "IDisplay.hpp"
#include "IModule.hpp" 

class Krell {
    private:
        static Krell* instance;
        Krell(Mode Mode);
    public:
        static Krell* getInstance(Mode Mode = NCURSES) {
            if (instance == nullptr) {
                instance = new Krell(Mode);
            }
            return instance;
        }

        ~Krell() {
            for (auto module : _modules) {
                delete module;
            }
        };

        static void destroy() {
            if (instance) {
                delete instance;
                instance = nullptr;
            }
        }

        void displayMode() const;
        static void switchDisplayMode();
        
    private:
        Mode _Mode;
        std::unique_ptr<IDisplay> _display;
        std::array<IModule *, 7> _modules;
};
