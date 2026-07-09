/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGRUSH2-leo.quinzler
** File description:
** new.c
*/

#include "new.h"
#include "player.h"

Object *new(const Class *class, ...)
{
    Object *obj;
    va_list args;

    if (!class)
        raise("new: Invalid class");
    obj = malloc(class->__size__);
    if (!obj)
        raise("new: Out of memory");
    memcpy(obj, class, class->__size__);
    if (class->__ctor__) {
        va_start(args, class);
        class->__ctor__(obj, &args);
        va_end(args);
    }
    return obj;
}

Object *va_new(const Class *class, va_list *ap)
{
    Object *obj;

    if (!class)
        raise("va_new: Invalid class");
    obj = malloc(class->__size__);
    if (!obj)
        raise("va_new: Out of memory");
    memcpy(obj, class, class->__size__);
    if (class->__ctor__)
        class->__ctor__(obj, ap);
    return obj;
}

void delete(Object *ptr)
{
    const Class *class;

    if (!ptr)
        raise("delete: Object is NULL");
    class = (const Class *)ptr;
    if (class->__dtor__)
        class->__dtor__(ptr);
    free(ptr);
}
