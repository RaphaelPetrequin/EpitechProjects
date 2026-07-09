/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** IDirectoryLister.cpp
*/

#include "IDirectoryLister.hpp"
#include <cstring>
#include <cerrno>

const char* IDirectoryLister::OpenFailureException::what() const noexcept
{
    return message.c_str();
}
