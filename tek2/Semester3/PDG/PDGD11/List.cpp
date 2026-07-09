/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD11-raphael.petrequin
** File description:
** List.cpp
*/

#include "List.hpp"

IObject*& List::front()
{
    if (empty()) throw InvalidOperationException();
    return head->object;
}

IObject* List::front() const
{
    if (empty()) throw InvalidOperationException();
    return head->object;
}

IObject*& List::back()
{
    if (empty()) throw InvalidOperationException();
    return tail->object;
}

IObject* List::back() const
{
    if (empty()) throw InvalidOperationException();
    return tail->object;
}

void List::pushBack(IObject* obj)
{
    Node* new_node = new Node(obj);
    if (empty()) {
        head = tail = new_node;
    } else {
        tail->next = new_node;
        new_node->prev = tail;
        tail = new_node;
    }
    ++list_size;
}

void List::pushFront(IObject* obj)
{
    Node* new_node = new Node(obj);
    if (empty()) {
        head = tail = new_node;
    } else {
        head->prev = new_node;
        new_node->next = head;
        head = new_node;
    }
    ++list_size;
}

void List::popFront()
{
    if (empty()) throw InvalidOperationException();
    Node* temp = head;
    head = head->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete temp->object;
    --list_size;
}

void List::popBack()
{
    if (empty()) throw InvalidOperationException();
    Node* temp = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete temp->object;
    --list_size;
}

void List::clear()
{
    while (!empty()) {
        delete head->object;
        popFront();
    }
}

void List::forEach(void(*function)(IObject*))
{
    Node* current = head;
    while (current) {
        function(current->object);
        current = current->next;
    }
}
