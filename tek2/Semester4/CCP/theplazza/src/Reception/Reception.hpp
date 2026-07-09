/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Reception.hpp
*/

#pragma once

#include <iostream>
#include <vector>
#include <cstdint>
#include <regex>
#include <sstream>
#include <map>
#include <unistd.h>
#include <sys/wait.h>
#include <thread>
#include <mutex>
#include <queue>
#include <condition_variable>
#include <chrono>
#include <atomic>
#include <sys/types.h>
#include <sys/stat.h>

#include "Type.hpp"
#include "Kitchen.hpp"

namespace Plazza
{
    class Reception
    {
        private:
            float _cookingTimeMultiplier;
            uint _cooksPerKitchen;
            uint _refillTime;
            uint _clock;
            std::map<int, int> _kitchenLoads;
            std::map<int, std::shared_ptr<PipeIPC>> _kitchenPipes;
            std::map<int, pid_t> _kitchenPIDs;
            int _kitchenCount;

            std::queue<std::string> _inputQueue;
            std::mutex _inputMutex;
            std::condition_variable _inputCond;
            std::atomic<bool> _running = true;

        public:
            Reception(float cookingTimeMultiplier, uint cooksPerKitchen, uint refillTime);
            ~Reception();

            void Run();

        private:
            void HandleInput(std::string input, std::vector<uint16_t> &pizzas);
            void ParseInput(std::string input, std::vector<uint16_t> &pizzas);

            void Prompt();

            int createKitchen();
            void sendPizzaToKitchen(uint16_t pizza);
    };
}
