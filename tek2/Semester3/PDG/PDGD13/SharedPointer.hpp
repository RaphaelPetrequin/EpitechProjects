/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** SharedPointer.hpp
*/

#pragma once

#include <iostream>

template <typename T>
class SharedPointer
{
    private:
        T* ptr;
        int* ref_count;

    public:
        explicit SharedPointer(T* p = nullptr) : ptr(p)
        {
            ref_count = new int(1);
        }

        SharedPointer(const SharedPointer& other) : ptr(other.ptr), ref_count(other.ref_count)
        {
            (*ref_count)++;
        }

        SharedPointer(SharedPointer&& other) noexcept : ptr(other.ptr), ref_count(other.ref_count)
        {
            other.ptr = nullptr;
            other.ref_count = nullptr;
        }

        SharedPointer& operator=(const SharedPointer& other)
        {
            if (this != &other)
            {
                reset();

                ptr = other.ptr;
                ref_count = other.ref_count;
                (*ref_count)++;
            }
            return *this;
        }

        SharedPointer& operator=(SharedPointer&& other) noexcept
        {
            if (this != &other)
            {
                reset();

                ptr = other.ptr;
                ref_count = other.ref_count;
                other.ptr = nullptr;
                other.ref_count = nullptr;
            }
            return *this;
        }

        SharedPointer& operator=(T* raw_ptr)
        {
            if (ptr != raw_ptr)
            {
                reset();

                ptr = raw_ptr;
                if (ptr) {
                    ref_count = new int(1);
                }
                else {
                    ref_count = nullptr;
                }
            }
            return *this;
        }

        ~SharedPointer()
        {
            reset();
        }

        void reset()
        {
            if (ref_count != nullptr && --(*ref_count) == 0)
            {
                delete ptr;
                delete ref_count;
            }
            ptr = nullptr;
            ref_count = nullptr;
        }

        T* get() const
        {
            return ptr;
        }

        T* operator->() const
        {
            return ptr;
        }

        T& operator*() const
        {
            return *ptr;
        }

        int use_count() const
        {
            return ref_count ? *ref_count : 0;
        }
};
