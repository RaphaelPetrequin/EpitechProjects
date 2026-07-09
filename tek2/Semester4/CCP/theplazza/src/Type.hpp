/*
** EPITECH PROJECT, 2025
** plazza
** File description:
** Pizza
*/

#pragma once

#include <string>

namespace Plazza
{
    namespace Type
    {
        enum PizzaType
        {
            Regina = 1 ,
            Margarita = 2 ,
            Americana = 4 ,
            Fantasia = 8 ,
            Special = 16
        };

        enum PizzaSize
        {
            S = 1 ,
            M = 2 ,
            L = 4 ,
            XL = 8 ,
            XXL = 16
        };

        enum Ingredients
        {
            Dough,
            Tomato,
            Gruyere,
            Ham,
            Mushroom,
            Steak,
            Eggplant,
            GoatCheese,
            ChiefLove,
            ChiefSauce,
            Undefined
        };

        struct EncodedPizza
        {
            uint16_t code; // encoded pizza (type + size)
            float multiplier;
        };

        struct Message
        {
            char type; // 'M' = message, 'P' = pizza
            std::string content; // if type == 'M', this holds the message (null-terminated)
            EncodedPizza ePizza; // if type == 'P', this holds the pizza data
        };

        inline std::string to_string(PizzaType type)
        {
            switch (type)
            {
                case Regina:    return "Regina";
                case Margarita: return "Margarita";
                case Americana: return "Americana";
                case Fantasia:  return "Fantasia";
                case Special:  return "Special";
                default:        return "Unknown";
            }
        }

        inline std::string to_string(PizzaSize size)
        {
            switch (size)
            {
                case S:   return "S";
                case M:   return "M";
                case L:   return "L";
                case XL:  return "XL";
                case XXL: return "XXL";
                default:  return "Unknown";
            }
        }
    }
}
