/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** DirectoryLister.hpp
*/

#pragma once

#include "IDirectoryLister.hpp"
#include <dirent.h>
#include <string>
#include <vector>
#include <iostream>

class DirectoryLister : public IDirectoryLister
{
    public:
        DirectoryLister();
        DirectoryLister(const std::string& path, bool hidden);
        ~DirectoryLister() override;

        bool open(const std::string& path, bool hidden) override;
        std::string get() override;

        // Delete copy/move constructors and assignment operators
        DirectoryLister(const DirectoryLister&) = delete;
        DirectoryLister& operator=(const DirectoryLister&) = delete;
        DirectoryLister(DirectoryLister&&) = delete;
        DirectoryLister& operator=(DirectoryLister&&) = delete;

    private:
        DIR* dir;
        std::vector<std::string> files;
        std::vector<std::string>::iterator it;
        std::string _currentPath;
        bool _showHidden;
};
