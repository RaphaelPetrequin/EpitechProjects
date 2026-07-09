/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** SafeDirectoryLister.hpp
*/

#pragma once

#include "IDirectoryLister.hpp"
#include <dirent.h>
#include <string>

class SafeDirectoryLister : public IDirectoryLister
{
    public:
        SafeDirectoryLister();
        SafeDirectoryLister(const std::string& path, bool hidden);
        ~SafeDirectoryLister() override;

        bool open(const std::string& path, bool hidden) override;
        std::string get() override;

        // Prevent copy/move operations
        SafeDirectoryLister(const SafeDirectoryLister&) = delete;
        SafeDirectoryLister& operator=(const SafeDirectoryLister&) = delete;
        SafeDirectoryLister(SafeDirectoryLister&&) = delete;
        SafeDirectoryLister& operator=(SafeDirectoryLister&&) = delete;

    private:
        DIR* dir;
        std::string _currentPath;
        bool _showHidden;
};
