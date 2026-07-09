/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** Exercice 06
*/

#include "new.h"
#include "list.h"
#include "iterator.h"
#include "stdio.h"
#include <stdlib.h>
#include <stdarg.h>

typedef struct list_class_s
{
    Container           base;
    Class               *_type;
    size_t              _size;
    Object              *_value;
    struct list_class_s *_next;
} ListClass;

typedef struct {
    Iterator    base;
    ListClass   *_list;
    size_t      _idx;
} ListIteratorClass;

static void ListIterator_ctor(ListIteratorClass *this, va_list *args)
{
    this->_list = va_arg(*args, ListClass *);
    this->_idx = va_arg(*args, size_t);
}

/*
 * 1. both iterators point to the same position in the same list
 * 2. both iterators have reached the end (idx == size)
 */
static bool ListIterator_eq(ListIteratorClass *this, ListIteratorClass *other)
{
    if (!this || !other) {
        return false;
    }
    return (this->_idx == other->_idx && 
        ((this->_list == other->_list) ||
        (this->_idx >= this->_list->_size &&
        other->_idx >= other->_list->_size)));
}

static bool ListIterator_gt(ListIteratorClass *this, ListIteratorClass *other)
{
    if (!this || !other) {
        return false;
    }
    return this->_idx > other->_idx;
}

static bool ListIterator_lt(ListIteratorClass *this, ListIteratorClass *other)
{
    if (!this || !other) {
        return false;
    }
    return this->_idx < other->_idx;
}

static void ListIterator_incr(ListIteratorClass *this)
{
    if (!this) {
        raise("Iterator is NULL");
    }
    if (!this->_list) {
        raise("Points to NULL list");
    }
    if (this->_idx < this->_list->_size) {
        this->_idx++;
        if (this->_list->_next) {
            this->_list = this->_list->_next;
        }
    }
}

static Object *ListIterator_getval(ListIteratorClass *this)
{
    if (!this) {
        raise("Iterator is NULL");
    }
    if (!this->_list) {
        raise("Points to NULL list");
    }
    if (this->_idx >= this->_list->_size) {
        raise("Iterator index out of bounds");
    }
    return this->_list->_value;
}

static void ListIterator_setval(ListIteratorClass *this, ...)
{
    va_list args;

    if (!this) {
        raise("Iterator is NULL");
    }
    if (!this->_list) {
        raise("Points to NULL list");
    }
    va_start(args, this);
    if (this->_list->_value) {
        delete(this->_list->_value);
    }
    this->_list->_value = va_new(this->_list->_type, &args);
    va_end(args);
}

static const ListIteratorClass  ListIteratorDescr = {
    {
        {
            .__size__ = sizeof(ListIteratorClass),
            .__name__ = "ListIterator",
            .__ctor__ = (ctor_t)&ListIterator_ctor,
            .__dtor__ = NULL,
            .__str__ = NULL,
            .__add__ = NULL,
            .__sub__ = NULL,
            .__mul__ = NULL,
            .__div__ = NULL,
            .__eq__ = (binary_comparator_t)&ListIterator_eq,
            .__gt__ = (binary_comparator_t)&ListIterator_gt,
            .__lt__ = (binary_comparator_t)&ListIterator_lt,
        },
        .__incr__ = (incr_t)&ListIterator_incr,
        .__getval__ = (getval_t)&ListIterator_getval,
        .__setval__ = (setval_t)&ListIterator_setval,
    },
    ._list = NULL,
};

static const Class  *ListIterator = (const Class *)&ListIteratorDescr;

static size_t   List_len(ListClass *this, ...)
{
    size_t count = 0;
    ListClass *current = NULL;

    if (!this) {
        return 0;
    }
    current = this;
    while (current) {
        count++;
        current = current->_next;
    }
    return count;
}

static ListClass *List_ctor_create_node(
    ListClass *current, va_list *args, size_t size, Class *type)
{
    Object *value = va_new(type, args);
    ListClass *new_node = malloc(sizeof(ListClass));

    if (!new_node) {
        raise("Out of memory");
    }
    new_node->_size = size;
    new_node->_value = value;
    new_node->_next = NULL;
    current->_next = new_node;
    return new_node;
}

static void List_ctor(ListClass *this, va_list *args)
{
    size_t size;
    Class *type;
    ListClass *current;

    if (!args) {
        raise("List ctor: Missing arguments for List");
    }
    size = va_arg(*args, size_t);
    type = va_arg(*args, Class *);
    this->_size = size;
    this->_type = type;
    this->_value = NULL;
    this->_next = NULL;
    current = this;
    for (size_t i = 0; i < size; i++) {
        if (i == 0) {
            this->_value = va_new(type, args);
            continue;
        }
        current = List_ctor_create_node(current, args, size, type);
    }
}


static void     List_dtor(ListClass *this, ...)
{
    ListClass *current = NULL;
    ListClass *next = NULL;

    if (!this) {
        return;
    }
    current = this->_next;
    next = NULL;
    while (current != NULL) {
        next = current->_next;
        if (current->_value) {
            delete(current->_value);
        }
        free(current);
        current = next;
    }
    if (this->_value) {
        delete(this->_value);
        this->_value = NULL;
    }
    this->_next = NULL;
}

static ListClass *get_node_at(ListClass *this, size_t index)
{
    ListClass *current = this;

    for (size_t i = 0; i < index; i++) {
        if (!current) {
            raise("Index out of range");
        }
        current = current->_next;
    }
    if (!current) {
        raise("Index out of range");
    }
    return current;
}

static void List_setitem(ListClass *this, ...)
{
    va_list args;
    size_t index;
    ListClass *node;

    if (!this) {
        raise("List_setitem: The list is NULL.");
    }
    va_start(args, this);
    index = va_arg(args, size_t);
    node = get_node_at(this, index);
    if (node->_value) {
        delete(node->_value);
    }
    node->_value = va_new(this->_type, &args);
    va_end(args);
}

static Object *List_getitem(ListClass *this, ...)
{
    va_list args;
    size_t index;
    ListClass *node;

    if (!this) {
        raise("List_getitem: The list is NULL.");
    }
    va_start(args, this);
    index = va_arg(args, size_t);
    va_end(args);
    node = get_node_at(this, index);
    return node->_value;
}

static Iterator *List_end(ListClass *this)
{
    if (!this) {
        raise("NULL pointer");
    }
    return (new(ListIterator, this, this->_size));
}

static Iterator *List_begin(ListClass *this)
{
    if (!this) {
        raise("NULL pointer");
    }
    return (new(ListIterator, this, 0));
}

static const ListClass  _descr = {
{
    {
            .__size__ = sizeof(ListClass),
            .__name__ = "List",
            .__ctor__ = (ctor_t)&List_ctor,
            .__dtor__ = (dtor_t)&List_dtor,
            .__str__ = NULL,
            .__add__ = NULL,
            .__sub__ = NULL,
            .__mul__ = NULL,
            .__div__ = NULL,
            .__eq__ = NULL,
            .__gt__ = NULL,
            .__lt__ = NULL,
        },
        .__len__ = (len_t)&List_len,
        .__begin__ = (iter_t)&List_begin,
        .__end__ = (iter_t)&List_end,
        .__getitem__ = (getitem_t)&List_getitem,
        .__setitem__ = (setitem_t)&List_setitem,
    },
    ._type = NULL,
};

const Class     *List = (const Class *)&_descr;
