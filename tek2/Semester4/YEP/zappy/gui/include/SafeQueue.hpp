/*
** EPITECH PROJECT, 2024
** gui
** File description:
** SafeQueue.hpp
*/

#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <optional>

template<typename T>
class SafeQueue
{
    public:
        void push(const T& value)
        {
            std::lock_guard<std::mutex> lock(mtx);
            q.push(value);
            cv.notify_one();
        }

        std::optional<T> pop()
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [&]{ return !q.empty() || stopped; });
            if (q.empty()) return std::nullopt;
            T value = std::move(q.front());
            q.pop();
            return value;
        }

        std::optional<T> try_pop()
        {
            std::lock_guard<std::mutex> lock(mtx);
            if (q.empty()) return std::nullopt;
            T value = std::move(q.front());
            q.pop();
            return value;
        }

        void stop()
        {
            std::lock_guard<std::mutex> lock(mtx);
            stopped = true;
            cv.notify_all();
        }

    private:
        std::queue<T> q;
        std::mutex mtx;
        std::condition_variable cv;
        bool stopped = false;
};