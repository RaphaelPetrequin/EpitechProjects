/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** DirectoryLister.cpp
*/

#include "DirectoryLister.hpp"
#include <cstring>  // For strerror
#include <algorithm> // For sorting

DirectoryLister::DirectoryLister() : dir(nullptr), _showHidden(false) {}

DirectoryLister::DirectoryLister(const std::string& path, bool hidden)
    : dir(nullptr), _showHidden(hidden)
{
    open(path, hidden);
}

DirectoryLister::~DirectoryLister()
{
    if (dir)
        closedir(dir);
}

bool DirectoryLister::open(const std::string& path, bool hidden)
{
    if (dir) {
        closedir(dir);
        dir = nullptr;
    }

    dir = opendir(path.c_str());
    if (!dir) {
        perror(path.c_str());
        files.clear();
        return false;
    }

    _currentPath = path;
    _showHidden = hidden;
    files.clear();

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string name = entry->d_name;
        if (!_showHidden && name[0] == '.')
            continue;
        files.push_back(name);
    }

    std::sort(files.begin(), files.end());  // Optional sorting
    it = files.begin();
    return true;
}

std::string DirectoryLister::get()
{
    if (it == files.end())
        return "";

    return *it++;
}
