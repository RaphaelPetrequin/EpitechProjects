/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** KoalaBot.hpp
*/

#pragma once

#include <string>
#include "Parts.hpp"

class KoalaBot
{
    private:
        std::string _serial;
        Arms _arms;
        Legs _legs;
        Head _head;

    public:
        KoalaBot(const std::string& serial = "Bob-01");
        ~KoalaBot();

        void setParts(const Arms&);
        void setParts(const Legs&);
        void setParts(const Head&);

        void swapParts(Arms&);
        void swapParts(Legs&);
        void swapParts(Head&);

        void informations() const;
        bool status() const;
};
