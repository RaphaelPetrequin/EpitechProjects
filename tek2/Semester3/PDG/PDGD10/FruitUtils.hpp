/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** FruitUtils.hpp
*/

#pragma once

#include "IFruit.hpp"
#include "FruitBox.hpp"
#include "Lemon.hpp"
#include "ACitrus.hpp"
#include "ABerry.hpp"
#include "ANut.hpp"

class FruitUtils
{
    public:
        static void sort(FruitBox& unsorted, FruitBox& lemon, FruitBox& citrus, FruitBox& berry);

        static FruitBox** pack(IFruit** fruits, unsigned int boxSize);

        static IFruit** unpack(FruitBox** fruitBoxes);
};
