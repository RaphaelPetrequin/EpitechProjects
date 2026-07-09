/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** UniquePointer.hpp
*/

#pragma once

#include <iostream>

template <typename Type>
class UniquePointer
{
    private:
        Type* ptr;

    public:
        explicit UniquePointer(Type* p = nullptr) : ptr(p) {}

        ~UniquePointer()
        {
            delete ptr;
        }

        UniquePointer(const UniquePointer&) = delete;
        UniquePointer& operator=(const UniquePointer&) = delete;

        UniquePointer(UniquePointer&& other) noexcept : ptr(other.ptr)
        {
            other.ptr = nullptr;
        }

        UniquePointer& operator=(UniquePointer&& other) noexcept
        {
            if (this != &other)
            {
                delete ptr;
                ptr = other.ptr;
                other.ptr = nullptr;
            }
            return *this;
        }

        UniquePointer& operator=(Type* newPtr)
        {
            if (ptr != newPtr)
            {
                delete ptr;
                ptr = newPtr;
            }
            return *this;
        }

        void reset()
        {
            delete ptr;
            ptr = nullptr;
        }

        Type* get() const
        {
            return ptr;
        }

        Type* operator->() const
        {
            return ptr;
        }

        Type& operator*() const
        {
            return *ptr;
        }
};
