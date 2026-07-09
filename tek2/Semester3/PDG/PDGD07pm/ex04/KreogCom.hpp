/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD07pm-raphael.petrequin
** File description:
** KreogCom.hpp
*/

#pragma once

#include <string>
#include <iostream>

class KreogCom
{
private:
    int m_serial;
    int _x;
    int _y;
    KreogCom *_next = 0;
    KreogCom *_prev = 0; // Nouveau pointeur pour le nœud précédent

public:
    KreogCom(int x, int y, int serial);
    ~KreogCom();
    void addCom(int x, int y, int serial); // Ajoute un nœud à la suite
    void addCom(KreogCom *com);
    void removeCom();                     // Supprime le nœud suivant
    KreogCom *getCom() const;
    KreogCom *getNext() const;            // Retourne le nœud suivant
    KreogCom *getPrev() const;            // Retourne le nœud précédent
    void ping() const;                    // Affiche les infos du nœud courant
    void locateSquad() const;             // Affiche les infos de toute la chaîne
};
