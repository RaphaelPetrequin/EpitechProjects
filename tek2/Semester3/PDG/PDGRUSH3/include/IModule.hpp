/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** IModule.hpp
*/

#pragma once
#include <string>
#include <sstream>
#include <iomanip>

class IModule {
    private:
        bool _isEnabled;
        std::string _title;
    protected:
        bool _hasDetails;
        bool _displayDetails;
    public:
        IModule() : _isEnabled(true) {}
        IModule(bool enabled, std::string moduleTitle = "UNKNOW") : _isEnabled(enabled), _title(moduleTitle), _hasDetails(false), _displayDetails(false) {}
        virtual ~IModule() = default;
        virtual void update() = 0;
        virtual std::string getInformations(int) = 0;
        virtual std::string getDetails(int) { return ""; }
        std::string getTitle() const { return _title; }
        bool isEnabled() const { return _isEnabled; }
        bool hasDetails() const { return _hasDetails; }
        void toggle() { _isEnabled = !_isEnabled; }
        void displayDetails(bool display) { _displayDetails = _hasDetails && display; }
};