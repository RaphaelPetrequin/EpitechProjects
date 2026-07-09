/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** BatteryModule.hpp
*/

#pragma once
#include <string>
#include <sys/sysinfo.h>
#include <fstream>
#include <filesystem>
#include "IModule.hpp"

class BatteryModule : public IModule {
    public:
        BatteryModule();
        ~BatteryModule() {};
        void update() override;
        std::string getDetails(int) override {return "";};
        std::string getInformations(int cols) override;
    private:
        std::string batteryName;
        std::string technology;
        long chargeNow;
        long chargeFull;
        int capacity;
        std::string status;
        void loadBatteryInfos();
};