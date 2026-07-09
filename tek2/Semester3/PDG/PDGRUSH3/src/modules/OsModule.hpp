/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** OsModule.hpp
*/

#pragma once
#include <string>
#include <sys/utsname.h>
#include <pwd.h>
#include <unistd.h>
#include "IModule.hpp"

class OsModule : public IModule {
    public:
        OsModule();
        ~OsModule() {};
        void update() override {};
        std::string getDetails(int) override {return "";};
        std::string getInformations(int cols) override;
    private:
        std::string _osName;
        std::string _kernelVersion;
        void loadOsName();
        void loadKernelVersion();
};