/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** UserModule.hpp
*/

#pragma once
#include <string>
#include <sys/utsname.h>
#include <pwd.h>
#include <unistd.h>
#include "IModule.hpp"

class UserModule : public IModule {
    public:
        UserModule();
        ~UserModule() {};
        void update() override {};
        std::string getInformations(int cols) override;
    private:
        std::string _userName;
        std::string _hostName;
        void loadUserName();
        void loadHostName();
};