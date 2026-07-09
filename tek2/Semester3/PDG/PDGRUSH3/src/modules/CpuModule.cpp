/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** CpuModule.cpp
*/

#include "CpuModule.hpp"

CpuModule::CpuModule() : IModule(true, "CPU INFORMATION")
{
    loadCpuInfos();
    _hasDetails = true;
    _displayDetails = false;
}

void CpuModule::update()
{
    _cpuFrequency = getCPUFrequency();
    updateCPUFrequencies();
}

void CpuModule::loadCpuInfos()
{
    LoadConstantCpuInfo();
    _cpuFrequency = getCPUFrequency();
    updateCPUFrequencies();
}


void CpuModule::LoadConstantCpuInfo()
{
    std::ifstream file("/proc/cpuinfo");
    std::string line;
    std::string modelName = "Unknown CPU";
    int coreCount = 0;

    while (std::getline(file, line)) {
        if (line.find("model name") != std::string::npos) {
            modelName = line.substr(line.find(":") + 2);
        }
        if (line.find("processor") != std::string::npos) {
            ++coreCount;
        }
    }
    _nbCpuCores = coreCount;
    for (int i = 0; i < _nbCpuCores; i++) {
        std::ifstream cpufile("/sys/devices/system/cpu/cpu" + std::to_string(i) + "/cpufreq/cpuinfo_max_freq");
        if (cpufile.is_open()) {
            cpufile >> _cpuCores[i]._maxFrequency;
            _cpuCores[i]._maxFrequency /= 1000;
            cpufile.close();
        }
    }
    _cpuModel = modelName;
}

std::string CpuModule::getCPUFrequency()
{
    std::ifstream file("/proc/cpuinfo");
    std::string line;
    std::string frequency = "Unknown";

    while (std::getline(file, line)) {
        if (line.find("cpu MHz") != std::string::npos) {
            frequency = line.substr(line.find(":") + 2);
            break;
        }
    }
    return frequency + " MHz";
}

void CpuModule::updateCPUFrequencies()
{
    std::ifstream file("/proc/cpuinfo");
    std::string line;
    int counter = 0;

    while (std::getline(file, line)) {
        if (counter == _nbCpuCores)
            break;
        if (line.find("cpu MHz") != std::string::npos) {
            try {
                size_t pos = line.find(":") + 2;
                int cpuUsage = std::stoi(line.substr(pos));
                _cpuCores[counter]._usageHistory.push_back(cpuUsage);
            } catch (const std::invalid_argument& e) {
                _cpuCores[counter]._usageHistory.push_back(0);
            }
            if (_cpuCores[counter]._usageHistory.size() > 15) {
                _cpuCores[counter]._usageHistory.pop_front();
            }
            counter++;
        }
    }
}

std::string CpuModule::getInformations(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "CPU Model:" <<  _cpuModel << "\n"
        << std::left << std::setw(cols / 3) << "Number of core:" << _nbCpuCores << "\n"
        << std::left << std::setw(cols / 3) << "Frequency 0:" << _cpuFrequency << "\n";

    oss << "\n";
    return oss.str();
}

std::string CpuModule::getDetails(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "CPU Model:" <<  _cpuModel << "\n"
        << std::left << std::setw(cols / 3) << "Number of core:" << _nbCpuCores << "\n";

    oss << "\nGraph of CPU Frequencies:\n";

    for (int i = 0; i < _nbCpuCores && i < 8 ; i+=3) {
        if (i + 2 < _nbCpuCores) {
            for (int j = 1; j <= 3; j++) {
                std::string core = "Core " + std::to_string(j + i) + ":";
                oss << std::left << std::setw(cols / 3) << core;
            }
            oss << "\n";
            std::array<std::deque<int>, 3> histories = {_cpuCores[i]._usageHistory, _cpuCores[i + 1]._usageHistory, _cpuCores[i + 2]._usageHistory};
            oss << GraphHelper::getMultipleGraph(histories, _cpuCores[i]._maxFrequency, cols);
        } else if (i + 1 < _nbCpuCores) {
            for (int j = 1; j <= 2; j++) {
                std::string core = "Core " + std::to_string(j + i);
                oss << std::left << std::setw(cols / 3) << core << ":";
            }
            oss << "\n";
            std::deque<int> empty(_cpuCores[i]._usageHistory.size(), 0);
            std::array<std::deque<int>, 3> histories = {_cpuCores[i]._usageHistory, _cpuCores[i + 1]._usageHistory, empty};
            oss << GraphHelper::getMultipleGraph(histories, _cpuCores[i]._maxFrequency, cols);
        } else {
            std::string core = "Core " + std::to_string(i) + ":";
            oss << std::left << std::setw(cols / 3) << core << "\n";
            std::deque<int> empty(_cpuCores[i]._usageHistory.size(), 0);
            std::deque<int> empty2(_cpuCores[i]._usageHistory.size(), 0);
            std::array<std::deque<int>, 3> histories = {_cpuCores[i]._usageHistory, empty, empty2};
            oss << GraphHelper::getMultipleGraph(histories, _cpuCores[i]._maxFrequency, cols);
        }
    }
    return oss.str();
}