/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD13-raphael.petrequin
** File description:
** Stack.cpp
*/

#include "Stack.hpp"

void Stack::push(double value)
{
    stack.push(value);
}

double Stack::pop()
{
    if (stack.empty())
    {
        throw Error("Empty stack");
    }
    double value = stack.top();
    stack.pop();
    return value;
}

double Stack::top() const
{
    if (stack.empty())
    {
        throw Error("Empty stack");
    }
    return stack.top();
}

void Stack::add()
{
    if (stack.size() < 2)
    {
        throw Error("Not enough operands");
    }
    double a = pop();
    double b = pop();
    push(a + b);
}

void Stack::sub()
{
    if (stack.size() < 2)
    {
        throw Error("Not enough operands");
    }
    double a = pop();
    double b = pop();
    push(a - b);
}

void Stack::mul()
{
    if (stack.size() < 2)
    {
        throw Error("Not enough operands");
    }
    double a = pop();
    double b = pop();
    push(a * b);
}

void Stack::div()
{
    if (stack.size() < 2)
    {
        throw Error("Not enough operands");
    }
    double a = pop();
    double b = pop();
    if (b == 0)
    {
        throw Error("Division by zero");
    }
    push(a / b);
}
