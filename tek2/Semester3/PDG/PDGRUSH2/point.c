/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Exercice 02
*/

#include <stdio.h>
#include "point.h"
#include "object.h"
#include "new.h"

typedef struct
{
    Class   base;
    int     x, y;
}   PointClass;

static void Point_ctor(PointClass *this, va_list *args)
{
    if (!args)
        raise("Missing arguments for Point");
    this->x = va_arg(*args, int);
    this->y = va_arg(*args, int);
}

static void Point_dtor(PointClass *this)
{
    if (!this)
        return;
    this->x = 0;
    this->y = 0;
}

static char *Point_str(PointClass *this)
{
    char *buffer = malloc(64);

    if (!buffer)
        raise("Point_str: Out of memory");
    snprintf(buffer, 64, "<Point (%d, %d)>", this->x, this->y);
    return buffer;
}

static Object *Point_sub(const PointClass *this, const PointClass *other)
{
    if (!this || !other) {
        raise("Point_sub: NULL pointer");
    }
    return new(Point, this->x - other->x , this->y - other->y);
}

static Object *Point_add(const PointClass *this, const PointClass *other)
{
    if (!this || !other) {
        raise("Point_add: NULL pointer");
    }
    return new(Point, this->x + other->x, this->y + other->y);
}

static const PointClass _description = {
    {
        .__size__ = sizeof(PointClass),
        .__name__ = "Point",
        .__ctor__ = (ctor_t)&Point_ctor,
        .__dtor__ = (dtor_t)&Point_dtor,
        .__str__ = (to_string_t)&Point_str,
        .__add__ = (binary_operator_t)&Point_add,
        .__sub__ = (binary_operator_t)&Point_sub,
        .__mul__ = NULL,
        .__div__ = NULL,
        .__eq__ = NULL,
        .__gt__ = NULL,
        .__lt__ = NULL
    },
    .x = 0,
    .y = 0
};

const Class   *Point = (const Class *)&_description;
