/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** DiskModule.cpp
*/

#include "DiskModule.hpp"
#include "helper/GraphHelper.hpp"

DiskModule::DiskModule() : IModule(true, "DISK INFORMATION")
{
    loadDiskData();
    _hasDetails = true;
    _displayDetails = false;
}

void DiskModule::update()
{
    loadDiskData();
}

void DiskModule::loadDiskData()
{
    struct statvfs stat;

    if (statvfs("/", &stat) != 0) {
        _totalBlocks = 0;
        _freeBlocks = 0;
        _blockSize = 0;
        _totalSpace = 0;
        _freeSpace = 0;
        return;
    }

    _totalBlocks = stat.f_blocks;
    _freeBlocks = stat.f_bfree;
    _blockSize = stat.f_frsize;

    _totalSpace = _totalBlocks * _blockSize;
    _freeSpace = _freeBlocks * _blockSize;
}

std::string DiskModule::getInformations(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "Total space:" << _totalSpace / 1000000000 << "Go\n"
        << std::left << std::setw(cols / 3) << "Free space:" << _freeSpace / 1000000000 << "Go\n\n";

    return oss.str();
}

std::string DiskModule::getDetails(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "Total Blocks:" <<  _totalBlocks << "\n"
        << std::left << std::setw(cols / 3) << "Free Blocks:" << _freeBlocks << "\n"
        << std::left << std::setw(cols / 3) << "Block size:" << _blockSize << "\n\n"
        << std::left << std::setw(cols / 3) << "Total space:" << _totalSpace / 1000000000 << "Go\n"
        << std::left << std::setw(cols / 3) << "Free space:" << _freeSpace / 1000000000 << "Go\n\n";

    oss << GraphHelper::getUsageGraph((_totalSpace - _freeSpace) * 100 / _totalSpace, cols);
    oss << "\n";
    return oss.str();
}