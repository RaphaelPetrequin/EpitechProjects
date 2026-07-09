/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** SafeDirectoryLister.cpp
*/

#include "SafeDirectoryLister.hpp"
#include <cstring>
#include <cerrno>

SafeDirectoryLister::SafeDirectoryLister() : dir(nullptr), _showHidden(false) {}

SafeDirectoryLister::SafeDirectoryLister(const std::string& path, bool hidden)
    : dir(nullptr), _showHidden(hidden)
{
    open(path, hidden);
}

SafeDirectoryLister::~SafeDirectoryLister()
{
    if (dir)
        closedir(dir);
}

bool SafeDirectoryLister::open(const std::string& path, bool hidden)
{
    if (dir) {
        closedir(dir);
        dir = nullptr;
    }

    dir = opendir(path.c_str());
    if (!dir)
        throw OpenFailureException(strerror(errno));  // Now using IDirectoryLister's exception

    _currentPath = path;
    _showHidden = hidden;
    return true;
}

std::string SafeDirectoryLister::get()
{
    if (!dir)
        throw NoMoreFileException();  // Now using IDirectoryLister's exception

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string name = entry->d_name;
        if (!_showHidden && name[0] == '.')
            continue;
        return name;
    }

    throw NoMoreFileException();
}
