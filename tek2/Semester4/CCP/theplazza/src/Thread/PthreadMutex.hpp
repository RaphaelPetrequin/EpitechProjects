/*
** EPITECH PROJECT, 2024
** Plazza_Bootstrap
** File description:
** PthreadMutex.hpp
*/

#pragma once

#include "IMutex.hpp"
#include <stdexcept>

class PthreadMutex : public IMutex
{
    private:
        pthread_mutex_t _mutex;

    public:
        PthreadMutex()
        {
            if (pthread_mutex_init(&_mutex, nullptr) != 0)
            {
                throw std::runtime_error("Failed to initialize mutex");
            }
        }

        ~PthreadMutex() override
        {
            pthread_mutex_destroy(&_mutex);
        }

        void lock() override
        {
            pthread_mutex_lock(&_mutex);
        }

        void unlock() override
        {
            pthread_mutex_unlock(&_mutex);
        }

        void trylock() override
        {
            if (pthread_mutex_trylock(&_mutex) != 0)
            {
                throw std::runtime_error("Failed to trylock mutex");
            }
        }

        // For internal access if needed (not required now)
        pthread_mutex_t* native_handle()
        {
            return &_mutex;
        }
};
