/*
** EPITECH PROJECT, 2024
** Plazza_Bootstrap
** File description:
** ScopedLock.hpp
*/

#pragma once

#include "IMutex.hpp"

class ScopedLock
{
    private:
        IMutex& _mutex;

    public:
        explicit ScopedLock(IMutex& mutex)
            : _mutex(mutex)
        {
            _mutex.lock();
        }

        ~ScopedLock() {
            _mutex.unlock();
        }

        ScopedLock(const ScopedLock&) = delete;
        ScopedLock& operator=(const ScopedLock&) = delete;
};
