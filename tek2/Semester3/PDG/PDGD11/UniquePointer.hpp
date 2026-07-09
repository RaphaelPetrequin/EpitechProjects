/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** UniquePointer.hpp
*/

#pragma once

#include "IObject.hpp"
#include <iostream>

class UniquePointer
{
    private:
        IObject* obj;

    public:
        UniquePointer() : obj(nullptr) {}

        UniquePointer(IObject* ptr) : obj(ptr) {}

        ~UniquePointer()
        {
            delete obj;
        }

        UniquePointer(const UniquePointer&) = delete;

        UniquePointer& operator=(const UniquePointer&) = delete;

        UniquePointer(UniquePointer&& other) noexcept : obj(other.obj)
        {
            other.obj = nullptr;
        }

        UniquePointer& operator=(UniquePointer&& other) noexcept
        {
            if (this != &other)
            {
                delete obj;
                obj = other.obj;
                other.obj = nullptr;
            }
            return *this;
        }

        UniquePointer& operator=(IObject* ptr)
        {
            if (obj != ptr)
            {
                delete obj;
                obj = ptr;
            }
            return *this;
        }

        void reset(IObject* ptr = nullptr)
        {
            delete obj;
            obj = ptr;
        }

        void swap(UniquePointer& other) noexcept
        {
            std::swap(obj, other.obj);
        }

        IObject& operator*() const
        {
            return *obj;
        }

        IObject* operator->() const
        {
            return obj;
        }
};
