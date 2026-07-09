/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD10-raphael.petrequin
** File description:
** FruitUtils.cpp
*/

#include "FruitUtils.hpp"

void FruitUtils::sort(FruitBox& unsorted, FruitBox& lemon, FruitBox& citrus, FruitBox& berry)
{
    unsigned int unsortedCount = unsorted.nbFruits();
    for (unsigned int i = 0; i < unsortedCount; ++i) {
        IFruit* fruit = unsorted.popFruit();
        if (!fruit) continue;

        if (dynamic_cast<Lemon*>(fruit)) {
            if (!lemon.pushFruit(fruit)) {
                unsorted.pushFruit(fruit);
                // if (!unsorted.pushFruit(fruit))
                //     delete fruit;
            }
        } else if (dynamic_cast<ACitrus*>(fruit)) {
            if (!citrus.pushFruit(fruit)) {
                unsorted.pushFruit(fruit);
                // if (!unsorted.pushFruit(fruit))
                //     delete fruit;
            }
        } else if (dynamic_cast<ABerry*>(fruit)) {
            if (!berry.pushFruit(fruit)) {
                unsorted.pushFruit(fruit);
                // if (!unsorted.pushFruit(fruit))
                //     delete fruit;
            }
        } else {
            unsorted.pushFruit(fruit);
            // if (!unsorted.pushFruit(fruit))
            //     delete fruit;
        }
    }
}

FruitBox** FruitUtils::pack(IFruit** fruits, unsigned int boxSize)
{
    if (!fruits || !fruits[0]) return nullptr;

    unsigned int count = 0;
    while (fruits[count] != nullptr) {
        ++count;
    }

    unsigned int numBoxes = (count + boxSize - 1) / boxSize;
    if (numBoxes == 0) return nullptr;

    FruitBox** fruitBoxes = new FruitBox*[numBoxes + 1];
    fruitBoxes[numBoxes] = nullptr;

    unsigned int fruitIndex = 0;
    for (unsigned int i = 0; i < numBoxes; ++i) {
        fruitBoxes[i] = new FruitBox(boxSize);

        for (unsigned int j = 0; j < boxSize && fruitIndex < count; ++j, ++fruitIndex) {
            if (!fruitBoxes[i]->pushFruit(fruits[fruitIndex])) {
                break;
            }
        }
    }

    return fruitBoxes;
}

IFruit** FruitUtils::unpack(FruitBox** fruitBoxes)
{
    std::vector<IFruit*> fruits;

    for (size_t index = 0; fruitBoxes[index] != nullptr; ++index)
        while (IFruit* fruit = fruitBoxes[index]->popFruit())
            fruits.push_back(fruit);

    fruits.push_back(nullptr);
    IFruit** fruitArray = new IFruit*[fruits.size()];
    std::copy(fruits.begin(), fruits.end(), fruitArray);
    return fruitArray;
}
