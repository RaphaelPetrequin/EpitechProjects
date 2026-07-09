/*
** EPITECH PROJECT, 2025
** Paradigms Seminar
** File description:
** FruitMixer.cpp
*/

#include "FruitMixer.hpp"
#include <iostream>

FruitMixer::FruitMixer() : _blade(nullptr) {}

FruitMixer::~FruitMixer() = default;

void FruitMixer::setBlade(IBlade* blade)
{
    _blade = blade;
}

// unsigned int FruitMixer::mixFruits(FruitBox& box) const
// {
//     if (!_blade) {
//         std::cout << "mixer has no blade" << std::endl;
//         return 0;
//     }

//     unsigned int totalVitamins = 0;
//     FruitBox tempBox(box.getSize());

//     size_t size = box.getSize();
//     for (size_t i = 0; i < size; i++) {
//         IFruit* fruit = box.popFruit();

//         if (fruit->isPeeled()) {
//             totalVitamins += (*_blade)(*fruit);
//             delete fruit;
//         } else {
//             tempBox.pushFruit(fruit);
//         }
//     }

//     for (size_t i = 0; i < size; i++) {
//         box.pushFruit(tempBox.popFruit());
//     }

//     return totalVitamins;
// }

unsigned int FruitMixer::mixFruits(FruitBox& box) const
{
    if (!_blade) {
        std::cerr << "mixer has no blade" << std::endl;
        return 0;
    }

    FruitBox tempBox(box.getSize());
    unsigned int totalVitamins = 0;
    IFruit* fruit;

    while ((fruit = box.popFruit()) != nullptr) {
        if (fruit->isPeeled()) {
            totalVitamins += (*_blade)(*fruit);
            delete fruit;
        } else {
            tempBox.pushFruit(fruit);
        }
        // totalVitamins += (*_blade)(*fruit);
        // delete fruit; // Ensure proper memory management
    }
    for (size_t i = 0; i < tempBox.getSize(); i++) {
        box.pushFruit(tempBox.popFruit());
    }

    return totalVitamins;
}
