/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** IDisplay.hpp
*/

#pragma once

#include <string>
#include "Enums.hpp"
#include <array>
#include "IModule.hpp"

class IDisplay
{
    protected:
        Mode _Mode;
        std::array<IModule *, 7> _modules;
        int selectedModule;;
        bool _displayDetails;
    public:
        IDisplay(Mode Mode, std::array<IModule*, 7> modules ) : _Mode(Mode), _modules(modules), selectedModule(0), _displayDetails(false) {};
        virtual ~IDisplay() = default;
        virtual void run() = 0;
        void displayHandleEvent(Key key);
        std::array<IModule *, 7> getModules() const { return _modules; }
};