/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** TimeModule.hpp
*/

#pragma once
#include <string>
#include <unistd.h>
#include "IModule.hpp"
#include <ctime>

class TimeModule : public IModule {
    public:
        TimeModule();
        ~TimeModule() {};
        void update() override;
        std::string getInformations(int cols) override;
    private:
        std::string _date;
        std::string _time;
        void loadDate();
        void loadTime();
};