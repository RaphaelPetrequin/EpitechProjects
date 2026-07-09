/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGRUSH2-leo.quinzler
** File description:
** int
*/

#include "int.h"
#include "new.h"
#include <stdio.h>

typedef struct {
    Class base;
    int _value;
} IntClass;

static void Int_ctor(IntClass *self, va_list *args)
{
    if (!self)
        raise("Int_ctor: Object is NULL");
    if (!args)
        raise("Int_ctor: requires arguments");
    self->_value = va_arg(*args, int);
}

static void Int_dtor(IntClass *self)
{
    if (!self)
        raise("Int_dtor: Object is NULL");
    self->_value = 0;
}

static Object *Int_add(IntClass *self, IntClass *other)
{
    if (!self || !other)
        raise("Int_add: NULL pointer");
    return new(Int, self->_value + other->_value);
}

static Object *Int_sub(IntClass *self, IntClass *other)
{
    if (!self || !other)
        raise("Int_sub: NULL pointer");
    return new(Int, self->_value - other->_value);
}

static Object *Int_mul(IntClass *self, IntClass *other)
{
    if (!self || !other)
        raise("Int_mul: NULL pointer");
    return new(Int, self->_value * other->_value);
}

static Object *Int_div(IntClass *self, IntClass *other)
{
    if (!self || !other)
        raise("Int_div: NULL pointer");
    if (other->_value == 0)
        raise("Int_div: Division by 0");
    return new(Int, self->_value / other->_value);
}

static bool Int_eq(IntClass *self, IntClass *other)
{
    if (!self || !other)
        raise("Int_eq: NULL pointer");
    return self->_value == other->_value;
}

static bool Int_lt(IntClass *self, IntClass *other)
{
    if (!self || !other)
        raise("Int_lt: NULL pointer");
    return self->_value < other->_value;
}

static bool Int_gt(IntClass *self, IntClass *other)
{
    if (!self || !other)
        raise("Int_gt: NULL pointer");
    return self->_value > other->_value;
}

static char *Int_str(IntClass *self)
{
    const IntClass *this;
    size_t size;
    char *str;

    if (!self)
        raise("Int_str: class is NULL");
    this = self;
    size = snprintf(NULL, 0, "%d", this->_value);
    str = malloc(size + 1);
    if (!str)
        raise("Int_str: Out of memory");
    snprintf(str, size + 1, "%d", this->_value);
    return str;
}

static const Class _description = {
    .__size__ = sizeof(IntClass),
    .__name__ = "Int",
    .__ctor__ = (ctor_t)&Int_ctor,
    .__dtor__ = (dtor_t)&Int_dtor,
    .__add__ = (binary_operator_t)&Int_add,
    .__sub__ = (binary_operator_t)&Int_sub,
    .__mul__ = (binary_operator_t)&Int_mul,
    .__div__ = (binary_operator_t)&Int_div,
    .__eq__ = (binary_comparator_t)&Int_eq,
    .__lt__ = (binary_comparator_t)&Int_lt,
    .__gt__ = (binary_comparator_t)&Int_gt,
    .__str__ = (to_string_t)&Int_str,
};

const Class *Int = (const Class *)&_description;
