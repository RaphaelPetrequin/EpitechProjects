/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** RamModule.hpp
*/

#pragma once
#include <string>
#include <sys/sysinfo.h>
#include <deque>
#include "IModule.hpp"
#include "helper/GraphHelper.hpp"

class RamModule : public IModule {
    public:
        RamModule();
        ~RamModule() {};
        void update() override;
        std::string getDetails(int cols) override;
        std::string getInformations(int cols) override;
    private:
        unsigned long _totalRam;
        unsigned long _freeRam;
        float _ramUsage;

        unsigned long _sharedRam;
        unsigned long _bufferRam;
        unsigned long _totalSwap;
        unsigned long _freeSwap;
        unsigned long _numProcesses; 
        unsigned long _availableRam;

        std::deque<int> _ramUsageHistory;
        void loadRamInfos();
};