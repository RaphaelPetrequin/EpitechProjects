/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** UserModule.cpp
*/

#include "UserModule.hpp"

UserModule::UserModule() : IModule(true, "USER INFORMATION")
{
    loadHostName();
    loadUserName();
}

void UserModule::loadUserName()
{
    struct passwd *pw = getpwuid(getuid());
    if (pw) {
        _userName = pw->pw_name;
    } else {
        _userName = "User Not found";
    }
}

void UserModule::loadHostName()
{
    char hostname[1024];
    if (gethostname(hostname, sizeof(hostname)) != 0) { 
        _hostName = "Unknown";
        return;
    }
    _hostName = std::string(hostname);
}

std::string UserModule::getInformations(int cols)
{
    std::ostringstream oss;

    oss << std::left << std::setw(cols / 3) << "User:" <<  _userName << "\n"
        << std::left << std::setw(cols / 3) << "Host:" << _hostName << "\n";

    oss << "\n";
    return oss.str();
}