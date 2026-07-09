/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** Stack.hpp
*/

#pragma once

#include <stack>
#include <stdexcept>
#include <string>

class Stack
{
    public:
        class Error : public std::exception
        {
            private:
                std::string message;
            public:
                explicit Error(const std::string& msg) : message(msg) {}
                const char* what() const noexcept override { return message.c_str(); }
        };

    private:
        std::stack<double> stack;

    public:
        void push(double value);
        double pop();
        double top() const;
        void add();
        void sub();
        void mul();
        void div();
};