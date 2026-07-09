/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGRUSH2-leo.quinzler
** File description:
** char
*/

#include "char.h"
#include "object.h"
#include <stdio.h>

typedef struct {
    Class base;
    char _value;
} CharClass;

static void Char_ctor(CharClass *self, va_list *args)
{
    if (!self)
        raise("Char_ctor: Object is NULL");
    if (!args)
        raise("Char_ctor: requires arguments");
    self->_value = (char)va_arg(*args, int);
}

static void Char_dtor(CharClass *self)
{
    if (!self)
        raise("Char_dtor: Object is NULL");
   self->_value = '\0';
}

static bool Char_eq(CharClass *self, CharClass *other)
{
    if (!self || !other)
        raise("Char_eq: Object is NULL");
    return self->_value == other->_value ? true : false;
}

static bool Char_lt(CharClass *self, CharClass *other)
{
    if (!self || !other)
        raise("Char_lt: Object is NULL");
    return self->_value < other->_value ? true : false;
}

static bool Char_gt(CharClass *self, CharClass *other)
{
    if (!self || !other)
        raise("Char_gt: Object is NULL");
    return self->_value > other->_value ? true : false;
}

static char *Char_str(CharClass *self)
{
    char *str = NULL;

    if (!self)
        raise("Char_str: Object is NULL");
    if (!self->_value)
        raise("Char_str: Object value is NULL");
    str = malloc(2);
    if (!str)
        raise("Out of memory");
    snprintf(str, 2, "%c", self->_value);
    return str;
}

static Object *Char_add(
    __attribute__((unused))CharClass *self,
    __attribute__((unused))CharClass *other)
{
    return NULL;
}

static Object *Char_sub(
    __attribute__((unused))CharClass *self,
    __attribute__((unused))CharClass *other)
{
    return NULL;
}

static Object *Char_mul(
    __attribute__((unused))CharClass *self,
    __attribute__((unused))CharClass *other)
{
    return NULL;
}

static Object *Char_div(
    __attribute__((unused))CharClass *self,
    __attribute__((unused))CharClass *other)
{
    return NULL;
}

static const Class _description = {
    .__size__ = sizeof(CharClass),
    .__name__ = "Char",
    .__ctor__ = (ctor_t)&Char_ctor,
    .__dtor__ = (dtor_t)&Char_dtor,
    .__eq__ = (binary_comparator_t)&Char_eq,
    .__lt__ = (binary_comparator_t)&Char_lt,
    .__gt__ = (binary_comparator_t)&Char_gt,
    .__str__ = (to_string_t)&Char_str,
    .__add__ = (binary_operator_t)&Char_add,
    .__sub__ = (binary_operator_t)&Char_sub,
    .__mul__ = (binary_operator_t)&Char_mul,
    .__div__ = (binary_operator_t)&Char_div,
};

const Class *Char = (const Class *)&_description;

