/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** ComponentFactory.cpp
*/

#include "ComponentFactory.hpp"

namespace nts
{
    using ComponentCreator = std::unique_ptr<IComponent>(*)(const std::string &);

    std::unique_ptr<IComponent> createInputComponent(const std::string &name) { return std::make_unique<InputComponent>(name); }
    std::unique_ptr<IComponent> createOutputComponent(const std::string &name) { return std::make_unique<OutputComponent>(name); }
    std::unique_ptr<IComponent> createTrueComponent(const std::string &name) { return std::make_unique<TrueComponent>(name); }
    std::unique_ptr<IComponent> createFalseComponent(const std::string &name) { return std::make_unique<FalseComponent>(name); }
    std::unique_ptr<IComponent> createClockComponent(const std::string &name) { return std::make_unique<ClockComponent>(name); }
    std::unique_ptr<IComponent> createAndComponent(const std::string &name) { return std::make_unique<AndComponent>(name); }
    std::unique_ptr<IComponent> createOrComponent(const std::string &name) { return std::make_unique<OrComponent>(name); }
    std::unique_ptr<IComponent> createXorComponent(const std::string &name) { return std::make_unique<XorComponent>(name); }
    std::unique_ptr<IComponent> createNotComponent(const std::string &name) { return std::make_unique<NotComponent>(name); }
    std::unique_ptr<IComponent> createLogerComponent(const std::string &name) { return std::make_unique<LogerComponent>(name); }
    std::unique_ptr<IComponent> createC2716Component(const std::string &name) { return std::make_unique<C2716Component>(name); }
    std::unique_ptr<IComponent> createC4001Component(const std::string &name) { return std::make_unique<C4001Component>(name); }
    std::unique_ptr<IComponent> createC4008Component(const std::string &name) { return std::make_unique<C4008Component>(name); }
    std::unique_ptr<IComponent> createC4011Component(const std::string &name) { return std::make_unique<C4011Component>(name); }
    std::unique_ptr<IComponent> createC4013Component(const std::string &name) { return std::make_unique<C4013Component>(name); }
    std::unique_ptr<IComponent> createC4017Component(const std::string &name) { return std::make_unique<C4017Component>(name); }
    std::unique_ptr<IComponent> createC4030Component(const std::string &name) { return std::make_unique<C4030Component>(name); }
    std::unique_ptr<IComponent> createC4040Component(const std::string &name) { return std::make_unique<C4040Component>(name); }
    std::unique_ptr<IComponent> createC4069Component(const std::string &name) { return std::make_unique<C4069Component>(name); }
    std::unique_ptr<IComponent> createC4071Component(const std::string &name) { return std::make_unique<C4071Component>(name); }
    std::unique_ptr<IComponent> createC4081Component(const std::string &name) { return std::make_unique<C4081Component>(name); }
    std::unique_ptr<IComponent> createC4094Component(const std::string &name) { return std::make_unique<C4094Component>(name); }
    std::unique_ptr<IComponent> createC4512Component(const std::string &name) { return std::make_unique<C4512Component>(name); }
    std::unique_ptr<IComponent> createC4514Component(const std::string &name) { return std::make_unique<C4514Component>(name); }
    std::unique_ptr<IComponent> createC4801Component(const std::string &name) { return std::make_unique<C4801Component>(name); }

    std::unique_ptr<IComponent> ComponentFactory::createComponent(ComponentType type, const std::string &name)
    {
        static const std::unordered_map<ComponentType, ComponentCreator> componentMap = {
            {CT_INPUT, createInputComponent},
            {CT_OUTPUT, createOutputComponent},
            {CT_TRUE, createTrueComponent},
            {CT_FALSE, createFalseComponent},
            {CT_CLOCK, createClockComponent},
            {CT_AND, createAndComponent},
            {CT_OR, createOrComponent},
            {CT_XOR, createXorComponent},
            {CT_NOT, createNotComponent},
            {CT_LOGER, createLogerComponent},
            {CT_2716, createC2716Component},
            {CT_4001, createC4001Component},
            {CT_4008, createC4008Component},
            {CT_4011, createC4011Component},
            {CT_4013, createC4013Component},
            {CT_4017, createC4017Component},
            {CT_4030, createC4030Component},
            {CT_4040, createC4040Component},
            {CT_4069, createC4069Component},
            {CT_4071, createC4071Component},
            {CT_4081, createC4081Component},
            {CT_4094, createC4094Component},
            {CT_4512, createC4512Component},
            {CT_4514, createC4514Component},
            {CT_4801, createC4801Component}
        };

        auto it = componentMap.find(type);
        if (it != componentMap.end())
        {
            return it->second(name);
        }

        throw std::invalid_argument("Unknown component type: " + std::to_string(type));
    }
}