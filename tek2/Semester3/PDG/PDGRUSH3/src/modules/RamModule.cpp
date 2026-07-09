/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** RamModule.cpp
*/

#include "RamModule.hpp"

RamModule::RamModule() : IModule(true, "RAM INFORMATION")
{
    loadRamInfos();
    _hasDetails = true;
    _displayDetails = false;
}

void RamModule::loadRamInfos()
{
    struct sysinfo info;
    if (sysinfo(&info) == 0) {
        _totalRam = info.totalram / (1024 * 1024);
        _freeRam = info.freeram / (1024 * 1024);
        _ramUsage = 100.0 - (100.0 * _freeRam / _totalRam);
        _sharedRam = info.sharedram / (1024 * 1024);
        _bufferRam = info.bufferram / (1024 * 1024);
        _totalSwap = info.totalswap / (1024 * 1024);
        _freeSwap = info.freeswap / (1024 * 1024);
        _numProcesses = info.procs;
        _availableRam = (info.freeram + info.bufferram) / (1024 * 1024);
    } else {
        _totalRam = 0;
        _freeRam = 0;
        _ramUsage = 0;
        _sharedRam = 0;
        _bufferRam = 0;
        _totalSwap = 0;
        _freeSwap = 0;
        _numProcesses = 0;
        _availableRam = 0;
    }
}

void RamModule::update()
{
    loadRamInfos();
    _ramUsageHistory.push_back(_ramUsage);
    if (_ramUsageHistory.size() > 60) {
        _ramUsageHistory.pop_front();
    }
}

std::string RamModule::getInformations(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "Total Ram:" <<  _totalRam << "\n"
        << std::left << std::setw(cols / 3) << "Free Ram:" << _freeRam << "\n"
        << std::left << std::setw(cols / 3) << "Ram Usage:" << _ramUsage << "%" << "\n";

    oss << "\n";
    return oss.str();
}

std::string RamModule::getDetails(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "Total Ram:" <<  _totalRam << "\n"
        << std::left << std::setw(cols / 3) << "Free Ram:" << _freeRam << "\n"
        << std::left << std::setw(cols / 3) << "Ram Usage:" << _ramUsage << "\n\n"
        << std::left << std::setw(cols / 3) << "Shared Ram:" <<  _sharedRam << (cols < 50 ? "\n" : "\t\t")
        << std::left << std::setw(cols / 3) << "Buffer Ram:" << _bufferRam << "\n"
        << std::left << std::setw(cols / 3) << "Total Swap:" <<  _totalSwap << (cols < 50 ? "\n" : "\t\t")
        << std::left << std::setw(cols / 3) << "Free Swap:" << _freeSwap << "\n"
        << std::left << std::setw(cols / 3) << "Nb Processes:" <<  _numProcesses << "\n"
        << std::left << std::setw(cols / 3) << "Available Ram:" << _freeRam << "\n\n";

    oss << "\nGraph of Ram Usage:\n";

    oss << GraphHelper::getGraph(_ramUsageHistory, 100, cols) << "\n";

    return oss.str();
}