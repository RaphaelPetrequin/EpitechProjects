/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD05-raphael.petrequin
** File description:
** string_init.c
*/

#include "string.h"

void string_init_bis(string_t *this)
{
    this->find_s = find_s;
    this->find_c = find_c;
    this->insert_s = insert_s;
    this->insert_c = insert_c;
    this->to_int = to_int;
    this->split_s = split_s;
    this->split_c = split_c;
    this->print = print;
    this->join_c = join_c;
    this->join_s = join_s;
    this->substr = substr;
}

void string_init(string_t *this, const char *s)
{
    if (this) {
        this->str = s ? strdup(s) : NULL;
        this->init = string_init;
        this->destroy = string_destroy;
        this->assign_s = assign_s;
        this->assign_c = assign_c;
        this->append_s = append_s;
        this->append_c = append_c;
        this->at = string_at;
        this->clear = clear;
        this->length = length;
        this->compare_s = compare_s;
        this->compare_c = compare_c;
        this->copy = copy;
        this->empty = empty;
        this->c_str = c_str;
        this->empty = empty;
        string_init_bis(this);
    }
}
