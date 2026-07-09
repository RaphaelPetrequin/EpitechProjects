/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** OsModule.cpp
*/

#include "OsModule.hpp"

OsModule::OsModule() : IModule(true, "OPERATING SYSTEM INFORMATION")
{
    loadOsName();
    loadKernelVersion();
}

void OsModule::loadOsName()
{
    struct utsname uts;
    if (uname(&uts) == -1) {
        _osName = "Unknown";
        return;
    }
    _osName = std::string(uts.sysname);
}

void OsModule::loadKernelVersion()
{
    struct utsname uts;
    if (uname(&uts) == -1) {
        _kernelVersion = "Unknown";
        return;
    }
    _kernelVersion = std::string(uts.release);
}


std::string OsModule::getInformations(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "Os:" <<  _osName << "\n"
        << std::left << std::setw(cols / 3) << "Kernel:" << _kernelVersion << "\n";

    oss << "\n";
    return oss.str();
}