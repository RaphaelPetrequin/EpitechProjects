/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGRUSH2-leo.quinzler
** File description:
** vertex.c
*/

#include "vertex.h"
#include "new.h"
#include "object.h"

typedef struct {
    Class base;
    int x;
    int y;
    int z;
} VertexClass;

static void Vertex_ctor(VertexClass *this, va_list *args)
{
    if (!args)
        raise("Missing arguments for Vertex");
    this->x = va_arg(*args, int);
    this->y = va_arg(*args, int);
    this->z = va_arg(*args, int);
}

static void Vertex_dtor(VertexClass *this)
{
    if (!this)
        return;
    this->x = 0;
    this->y = 0;
    this->z = 0;
}

static char *Vertex_str(VertexClass *this)
{
    char *buffer = malloc(64);

    if (!buffer)
        raise("Vertex_str: Out of memory");
    snprintf(buffer, 64, "<Vertex (%d, %d, %d)>", this->x, this->y, this->z);
    return buffer;
}

static Object *Vertex_sub(const VertexClass *this, const VertexClass *other)
{
    if (!this || !other) {
        raise("Vertex_sub: NULL pointer");
    }
    return new(Vertex, this->x - other->x, this->y - other->y, this->z - other->z);
}

static Object *Vertex_add(const VertexClass *this, const VertexClass *other)
{
    if (!this || !other) {
        raise("Vertex_add: NULL pointer");
    }
    return new(Vertex, this->x + other->x, this->y + other->y, this->z + other->z);
}

static const VertexClass _description =
{
    {
        .__size__ = sizeof(VertexClass),
        .__name__ = "Vertex",
        .__ctor__ = (ctor_t)&Vertex_ctor,
        .__dtor__ = (dtor_t)&Vertex_dtor,
        .__str__ = (to_string_t)&Vertex_str,
        .__add__ = (binary_operator_t)&Vertex_add,
        .__sub__ = (binary_operator_t)&Vertex_sub,
    },
    .x = 0,
    .y = 0,
    .z = 0
};

const Class *Vertex = (const Class *)&_description;
