/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGRUSH2-leo.quinzler
** File description:
** float
*/

#include "new.h"
#include "float.h"
#include <stdio.h>

typedef struct {
    Class base;
    float _value;
} FloatClass;

static void Float_ctor(FloatClass *self, va_list *args)
{
    if (!self)
        raise("Float_ctor: Object is NULL");
    if (!args)
        raise("Float_ctor: requires arguments");
    self->_value = (float)va_arg(*args, double);
}

static void Float_dtor(FloatClass *self)
{
    if (!self)
        raise("Float_dtor: Object is NULL");
    self->_value = 0.0f;
}

static Object *Float_add(FloatClass *self, FloatClass *other)
{
    if (!self || !other)
        raise("Float_add: NULL pointer");
    return new(Float, self->_value + other->_value);
}

static Object *Float_sub(FloatClass *self, FloatClass *other)
{
    if (!self || !other)
        raise("Float_sub: NULL pointer");
    return new(Float, self->_value - other->_value);
}

static Object *Float_mul(FloatClass *self, FloatClass *other)
{
    if (!self || !other)
        raise("Float_mul: NULL pointer");
    return new(Float, self->_value * other->_value);
}

static Object *Float_div(FloatClass *self, FloatClass *other)
{
    float abs_other_value;

    if (!self || !other)
        raise("Float_div: NULL pointer");
    abs_other_value = (other->_value < 0.0f) ? -other->_value : other->_value;
    if (abs_other_value < 1e-6)
        raise("Float_div: Division by 0");
    return new(Float, self->_value / other->_value);
}

static bool Float_eq(FloatClass *self, FloatClass *other)
{
    if (!self || !other)
        return false;
    return self->_value == other->_value ? true : false;
}

static bool Float_lt(FloatClass *self, FloatClass *other)
{
    if (!self || !other)
        return false;
    return self->_value < other->_value;
}

static bool Float_gt(FloatClass *self, FloatClass *other)
{
    if (!self || !other)
        return false;
    return self->_value > other->_value;
}

static char *Float_str(FloatClass *self)
{
    size_t size = 0;
    char *str = NULL;

    if (!self)
        raise("Float_str: Object is NULL");
    size = snprintf(NULL, 0, "%.6f", self->_value);
    str = malloc(size + 1);
    if (!str)
        raise("Float_str: Out of memory");
    snprintf(str, size + 1, "%.6f", self->_value);
    return str;
}

static const Class _description = {
    .__size__ = sizeof(FloatClass),
    .__name__ = "Float",
    .__ctor__ = (ctor_t)&Float_ctor,
    .__dtor__ = (dtor_t)&Float_dtor,
    .__add__ = (binary_operator_t)&Float_add,
    .__sub__ = (binary_operator_t)&Float_sub,
    .__mul__ = (binary_operator_t)&Float_mul,
    .__div__ = (binary_operator_t)&Float_div,
    .__eq__ = (binary_comparator_t)&Float_eq,
    .__lt__ = (binary_comparator_t)&Float_lt,
    .__gt__ = (binary_comparator_t)&Float_gt,
    .__str__ = (to_string_t)&Float_str,
};

const Class *Float = (const Class *)&_description;
