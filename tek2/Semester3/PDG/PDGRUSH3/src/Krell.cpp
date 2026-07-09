/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** Krell.cpp
*/

#include "Krell.hpp"
#include "modules/CpuModule.hpp"
#include "modules/RamModule.hpp"
#include "modules/OsModule.hpp"
#include "modules/TimeModule.hpp"
#include "modules/DiskModule.hpp"
#include "modules/UserModule.hpp"
#include "modules/BatteryModule.hpp"
#include "display/NcursesDisplay.hpp"
#include "display/SFMLDisplay.hpp"
#include <iostream>

Krell* Krell::instance = nullptr;

Krell::Krell(Mode Mode) : _Mode(Mode)
{
    _modules[CPU] = new CpuModule();
    _modules[RAM] = new RamModule();
    _modules[OS] = new OsModule();
    _modules[TIME] = new TimeModule();
    _modules[USER] = new UserModule();
    _modules[BATTERY] = new BatteryModule();
    _modules[DISK] = new DiskModule();
    if (Mode == NCURSES)
        _display = std::make_unique<NcursesDisplay>(_modules);
    if (Mode == SFML)
        _display = std::make_unique<SFMLDisplay>(_modules);
}

void Krell::switchDisplayMode()
{
    if (Krell::instance == nullptr)
        return;
    Krell::getInstance()->_modules = Krell::getInstance()->_display->getModules();
    Krell::instance->_display.reset();

    if (Krell::instance->_Mode == NCURSES)
        Krell::instance->_Mode = SFML;
    else
        Krell::instance->_Mode = NCURSES;

    if (Krell::instance->_Mode == NCURSES) {
        Krell::instance->_display = std::make_unique<NcursesDisplay>(Krell::instance->_modules);
    }
    if (Krell::instance->_Mode == SFML) {
        Krell::instance->_display = std::make_unique<SFMLDisplay>(Krell::instance->_modules);
    }
    Krell::instance->_display->run();

}


void Krell::displayMode() const
{
    _display->run();
}
