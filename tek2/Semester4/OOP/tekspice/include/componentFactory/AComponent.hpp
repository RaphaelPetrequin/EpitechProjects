/*
** EPITECH PROJECT, 2024
** Bs_NanoTekSpice
** File description:
** AComponent.hpp
*/

#pragma once

#include "IComponent.hpp"
#include <array>

namespace nts
{
    class AComponent : public IComponent
    {
        protected:
            std::unordered_map<std::size_t, std::pair<IComponent*, std::size_t>> links;
            std::string name;
            ComponentType type;
            bool isComputing = false;

        public:
            AComponent(const std::string &name, ComponentType type, std::size_t nbPins) : name(name), type(type)
            {
                for (std::size_t i = 1; i <= nbPins; i++)
                {
                    links[i] = { nullptr, 0 };
                }
            }

            virtual ~AComponent() = default;

            virtual Tristate compute(std::size_t tick, std::size_t pin) = 0;

            void setLink(std::size_t pin, IComponent& other, std::size_t otherPin) override
            {
                links[pin] = { &other, otherPin };
            }

            Tristate getState(std::size_t tick, std::size_t pin) const
            {
                if (links.find(pin) != links.end())
                {
                    return links.at(pin).first->compute(tick, links.at(pin).second);
                }
                return UNDEFINED;
            }

            std::string getName() override
            {
                return name;
            }

            ComponentType getType() override
            {
                return type;
            }

            void computing()
            {
                isComputing = !isComputing;
            }
    };
}