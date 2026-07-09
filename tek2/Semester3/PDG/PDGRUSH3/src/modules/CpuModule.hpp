/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** CpuModule.hpp
*/

#pragma once
#include <string>
#include <sys/sysinfo.h>
#include <fstream>
#include <array>
#include <deque>
#include "IModule.hpp"
#include "helper/GraphHelper.hpp"

class CpuModule : public IModule {
    public:
        CpuModule();
        ~CpuModule() {};
        void update() override;
        std::string getDetails(int cols) override;
        std::string getInformations(int cols) override;
    private:
        class core {
            public:
                int _maxFrequency;
                std::deque<int> _usageHistory;
        };
        std::string _cpuModel;
        int _nbCpuCores;
        int _maxCpuUsage;
        std::array<core , 32> _cpuCores;
        std::string _cpuFrequency;
        void loadCpuInfos();
        void LoadConstantCpuInfo();
        std::string getCPUFrequency();
        void updateCPUFrequencies();
};