/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Kitchen.hpp
*/

#pragma once

#include "PizzaFactory.hpp"
#include "IPC.hpp"
#include "Type.hpp"
#include "SafeQueue.hpp"
#include "PthreadMutex.hpp"
#include "Thread.hpp"
#include "ScopedLock.hpp"

#include <iostream>
#include <unistd.h>
#include <thread>
#include <chrono>
#include <sys/select.h>
#include <vector>
#include <memory>
#include <atomic>

namespace Plazza
{
    class Kitchen
    {
        private:
            uint _id;
            std::vector<int> _fridge;
            uint _cookPerKitchen;
            uint _refillTime;
            SafeQueue<Type::EncodedPizza> _pizzaQueue;
            std::vector<std::thread> _cookThreads;
            PthreadMutex _fridgeMutex;
            int _writeFd;
            std::atomic<bool> _running;
            std::atomic<int> _activeCooks;
            std::chrono::steady_clock::time_point _lastAllIdleCheck;

            void cookWorker(int id);

        public:
            Kitchen(uint id, uint cookPerKitchen, uint refillTime);
            ~Kitchen();
            void run(PipeIPC& ipc);
            void status(void);
    };
}
