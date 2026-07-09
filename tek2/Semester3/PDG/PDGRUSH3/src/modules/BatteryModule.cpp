/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** BatteryModule.cpp
*/

#include "BatteryModule.hpp"
#include "Enums.hpp"
#include <iostream>
#include <stdexcept>

BatteryModule::BatteryModule() : IModule(true, "BATTERY INFORMATION")
{
    std::string batteryDir = "/sys/class/power_supply/BAT0";
    if (std::filesystem::exists(batteryDir) && std::filesystem::is_directory(batteryDir)) {
        batteryName = "BAT0";
    } else {
        batteryName = "BAT1";
    }
    loadBatteryInfos();
}

void BatteryModule::loadBatteryInfos()
{
    std::ifstream file;
    std::string line;
    
    file.open("/sys/class/power_supply/" + batteryName + "/technology");
    if (file) std::getline(file, technology);
    file.close();
    
    file.open("/sys/class/power_supply/" + batteryName + "/charge_now");
    if (!file) file.open("/sys/class/power_supply/" + batteryName + "/energy_now");
    if (file) {
        std::getline(file, line);
        chargeNow = std::stol(line);
    }
    file.close();
    
    file.open("/sys/class/power_supply/" + batteryName + "/charge_full");
    if (!file) file.open("/sys/class/power_supply/" + batteryName + "/energy_full");
    if (file) {
        std::getline(file, line);
        chargeFull = std::stol(line);
    }
    file.close();
    
    file.open("/sys/class/power_supply/" + batteryName + "/capacity");
    if (file) {
        std::getline(file, line);
        capacity = std::stoi(line);
    }
    file.close();
    
    file.open("/sys/class/power_supply/" + batteryName + "/status");
    if (file) std::getline(file, status);
    file.close();
}

std::string BatteryModule::getInformations(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "Battery:" << batteryName << "\n"
        << std::left << std::setw(cols / 3) << "Technology:" << technology << "\n"
        << std::left << std::setw(cols / 3) << "Charge:" 
        << chargeNow << " / " << chargeFull << " (" << capacity << "%)\n"
        << std::left << std::setw(cols / 3) << "Status:" << status << "\n";
 
    oss << "\n";
    return oss.str();
}


void BatteryModule::update()
{
    loadBatteryInfos();
}
