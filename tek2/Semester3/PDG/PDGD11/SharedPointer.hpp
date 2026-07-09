/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** SharedPointer.hpp
*/

#pragma once

#include <iostream>
#include "IObject.hpp"

class SharedPointer {
private:
    IObject* ptr;
    std::size_t* refCount;

public:
    SharedPointer() : ptr(nullptr), refCount(new std::size_t(0)) {}

    explicit SharedPointer(IObject* p) : ptr(p), refCount(new std::size_t(1)) {}

    SharedPointer(const SharedPointer& other) : ptr(other.ptr), refCount(other.refCount) {
        if (ptr) (*refCount)++;
    }

    SharedPointer(SharedPointer&& other) noexcept : ptr(other.ptr), refCount(other.refCount) {
        other.ptr = nullptr;
        other.refCount = nullptr;
    }

    ~SharedPointer() { reset(); }

    SharedPointer& operator=(const SharedPointer& other) {
        if (this != &other) {
            reset();
            ptr = other.ptr;
            refCount = other.refCount;
            if (ptr) (*refCount)++;
        }
        return *this;
    }

    SharedPointer& operator=(SharedPointer&& other) noexcept {
        if (this != &other) {
            reset();
            ptr = other.ptr;
            refCount = other.refCount;
            other.ptr = nullptr;
            other.refCount = nullptr;
        }
        return *this;
    }

    SharedPointer& operator=(IObject* p) {
        reset();
        ptr = p;
        refCount = new std::size_t(1);
        return *this;
    }

    void reset(IObject* p = nullptr) {
        if (ptr && --(*refCount) == 0) {
            delete ptr;
            delete refCount;
        }
        ptr = p;
        refCount = (p ? new std::size_t(1) : new std::size_t(0));
    }

    void swap(SharedPointer& other) {
        std::swap(ptr, other.ptr);
        std::swap(refCount, other.refCount);
    }

    IObject& operator*() const { return *ptr; }
    IObject* operator->() const { return ptr; }
    std::size_t use_count() const { return *refCount; }
};
