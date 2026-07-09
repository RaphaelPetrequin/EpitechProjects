/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** PizzaFactory.cpp
*/

#include "PizzaFactory.hpp"
#include "Margarita.hpp"
#include "Regina.hpp"
#include "Americana.hpp"
#include "Fantasia.hpp"
#include "Special.hpp"
#include "Type.hpp"

namespace Plazza
{
    std::unique_ptr<IPizza> PizzaFactory::createPizza(Type::PizzaType type, Type::PizzaSize size, float cookingTimeMultiplier)
    {
        switch (type)
        {
            case Type::PizzaType::Margarita:
                return std::make_unique<Margarita>(cookingTimeMultiplier, type, size);
            case Type::PizzaType::Regina:
                return std::make_unique<Regina>(cookingTimeMultiplier, type, size);
            case Type::PizzaType::Americana:
                return std::make_unique<Americana>(cookingTimeMultiplier, type, size);
            case Type::PizzaType::Fantasia:
                return std::make_unique<Fantasia>(cookingTimeMultiplier, type, size);
            case Type::PizzaType::Special:
                return std::make_unique<Special>(cookingTimeMultiplier, type, size);
            default:
                throw std::invalid_argument("Unknown pizza type");
        }
    }

    std::unique_ptr<IPizza> PizzaFactory::fromEncoded(const uint16_t &encodedPizzas, float cookingTimeMultiplier)
    {
        std::unique_ptr<IPizza> pizzas;
        auto [type, size] = decode(encodedPizzas);

        pizzas = createPizza(type, size, cookingTimeMultiplier);

        return pizzas;
    }

    uint16_t PizzaFactory::encode(Type::PizzaType type, Type::PizzaSize size)
    {
        return (static_cast<uint16_t>(type) << 8) | static_cast<uint16_t>(size);
    }

    std::pair<Type::PizzaType, Type::PizzaSize> PizzaFactory::decode(uint16_t encoded)
    {
        Type::PizzaType type = static_cast<Type::PizzaType>((encoded >> 8) & 0xFF);
        Type::PizzaSize size = static_cast<Type::PizzaSize>(encoded & 0xFF);
        return {type, size};
    }
}
