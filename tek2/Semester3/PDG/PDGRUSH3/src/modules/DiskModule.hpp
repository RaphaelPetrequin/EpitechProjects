/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** DiskModule.hpp
*/

#pragma once
#include <string>
#include <sys/sysinfo.h>
#include <fstream>
#include <filesystem>
#include "IModule.hpp"
#include <sys/statvfs.h>


class DiskModule : public IModule {
    public:
        DiskModule();
        ~DiskModule() {};
        void update() override;
        std::string getDetails(int) override;
        std::string getInformations(int cols) override;
    private:
        unsigned long _totalBlocks;
        unsigned long _freeBlocks;
        unsigned long _blockSize;
        unsigned long _totalSpace;
        unsigned long _freeSpace;
        void loadDiskData();
};

