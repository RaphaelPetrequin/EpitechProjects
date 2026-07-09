/*
** EPITECH PROJECT, 2024
** Plazza_Bootstrap
** File description:
** Thread.hpp
*/

#pragma once

#include <pthread.h>
#include <functional>
#include <stdexcept>
#include "ThreadStatus.hpp"

class Thread
{
    private:
        pthread_t _thread;
        ThreadStatus _status;
        std::function<void()> _func;

        static void* threadEntry(void* arg)
        {
            Thread* self = static_cast<Thread*>(arg);
            self->_status = ThreadStatus::Running;
            self->_func();
            self->_status = ThreadStatus::Dead;
            return nullptr;
        }

    public:
        Thread(std::function<void()> func)
            : _status(ThreadStatus::Created), _func(std::move(func)) {}

        void start()
        {
            if (_status != ThreadStatus::Created)
            {
                throw std::runtime_error("Thread already started");
            }

            if (pthread_create(&_thread, nullptr, &Thread::threadEntry, this) != 0)
            {
                throw std::runtime_error("Failed to create thread");
            }
        }

        void join()
        {
            if (_status == ThreadStatus::Created)
                throw std::runtime_error("Thread not started");
            pthread_join(_thread, nullptr);
        }

        ThreadStatus getStatus() const
        {
            return _status;
        }

        Thread(const Thread&) = delete;
        Thread& operator=(const Thread&) = delete;
};
