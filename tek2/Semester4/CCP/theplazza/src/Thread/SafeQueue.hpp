/*
** EPITECH PROJECT, 2024
** Plazza_Bootstrap
** File description:
** SafeQueue.hpp
*/

#pragma once

#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>

template <typename T>
class ISafeQueue
{
    public:
        virtual ~ISafeQueue() = default;
        virtual void push(const T& value) = 0;
        virtual bool tryPop(T& value) = 0;
        virtual T pop() = 0;
        virtual void shutdown() = 0;
};

template <typename T>
class SafeQueue : public ISafeQueue<T>
{
    public:
        SafeQueue() : m_shutdown(false) {}

        virtual ~SafeQueue() = default;

        bool empty()
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            return m_queue.empty();
        }

        void push(const T& value) override
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_queue.push(value);
            m_cv.notify_one();  // Notify one waiting thread (if any)
        }

        bool tryPop(T& value) override
        {
            std::unique_lock<std::mutex> lock(m_mutex);

            if (m_queue.empty()) // If the queue is empty, return false
            {
                return false;
            }

            value = m_queue.front(); // Pop the front element
            m_queue.pop();
            return true;
        }

        T pop() override // Blocks until an element is available in the queue, then pops it
        {
            std::unique_lock<std::mutex> lock(m_mutex);

            m_cv.wait(lock, [this]() { return !m_queue.empty() || m_shutdown; }); // Block until the queue is not empty or shutdown flag is set

            if (m_queue.empty())
            {
                return T();  // Return a default-constructed T if shutdown and no items left
            }

            T value = m_queue.front(); // Pop the front element
            m_queue.pop();
            return value;
        }

        void shutdown() override // Set shutdown flag to true
        {
            std::unique_lock<std::mutex> lock(m_mutex);
            m_shutdown = true;
            m_cv.notify_all();  // Wake up all consumers to exit gracefully
        }

    private:
        std::queue<T> m_queue;         // The queue to store items
        std::mutex m_mutex;            // Mutex to protect the queue
        std::condition_variable m_cv;  // Condition variable for synchronization
        bool m_shutdown;               // Flag to indicate shutdown
};
