/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** TimeModule.cpp
*/

#include "TimeModule.hpp"

TimeModule::TimeModule() : IModule(true, "TIME INFORMATION")
{
    loadDate();
    loadTime();
}

void TimeModule::loadDate()
{
    time_t t = time(0);
    struct tm *now = localtime(&t);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d", now);
    _date = std::string(buf);
}

void TimeModule::loadTime()
{
    time_t t = time(0);
    struct tm *now = localtime(&t);
    char buf[80];
    strftime(buf, sizeof(buf), "%H:%M:%S", now);
    _time = std::string(buf);
}


std::string TimeModule::getInformations(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "Date:" <<  _date << "\n"
        << std::left << std::setw(cols / 3) << "Time:" << _time << "\n";

    oss << "\n";
    return oss.str();
}

void TimeModule::update()
{
    loadDate();
    loadTime();
}