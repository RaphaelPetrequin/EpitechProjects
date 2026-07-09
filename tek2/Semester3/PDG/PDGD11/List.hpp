/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** List.hpp
*/

#pragma once

#include <stdexcept>
#include <iostream>
#include "IObject.hpp"

class List
{
public:
    // Exception for invalid operations
    class InvalidOperationException : public std::exception {
        const char* what() const noexcept override {
            return "Invalid operation on empty list";
        }
    };

    List() : head(nullptr), tail(nullptr), list_size(0) {}

    ~List() { clear(); }

    bool empty() const { return list_size == 0; }

    std::size_t size() const { return list_size; }

    IObject*& front();

    IObject* front() const;

    IObject*& back();

    IObject* back() const;

    void pushBack(IObject* obj);

    void pushFront(IObject* obj);

    void popFront();

    void popBack();

    void clear();

    void forEach(void(*function)(IObject*));

private:
    struct Node {
        IObject* object;
        Node* next;
        Node* prev;

        Node(IObject* obj) : object(obj), next(nullptr), prev(nullptr) {}
    };

    Node* head;
    Node* tail;
    std::size_t list_size;
};
