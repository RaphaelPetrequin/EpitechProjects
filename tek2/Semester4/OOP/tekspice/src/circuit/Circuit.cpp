/*
** EPITECH PROJECT, 2024
** Bs_NanoTekSpice
** File description:
** Circuit.cpp
*/

#include "Circuit.hpp"
#include "OutputComponent.hpp"
#include "InputComponent.hpp"
#include "ComponentFactory.hpp"
#include "ComponentType.hpp"
#include <iostream>
#include <algorithm>

namespace nts
{
    Circuit::Circuit(std::pair<type::Chipset, type::Link> fileValues)
        : _links(fileValues.second)
    {
        type::Chipset chipset = fileValues.first;

        std::vector<std::pair<nts::ComponentType, std::string>> sortedChips(chipset.begin(), chipset.end());

        std::sort(sortedChips.begin(), sortedChips.end(), [](const auto &a, const auto &b)
        {
            return a.second < b.second;
        });

        for (const auto &[type, name] : sortedChips) {
            _components.push_back(ComponentFactory::createComponent(type, name));
        }

        setupLink();
    }

    Circuit::~Circuit() {}

    IComponent *Circuit::getComponent(const std::string &name) const
    {
        for (auto &component : _components)
        {
            if (component.get()->getName() == name)
            {
                return component.get();
            }
        }
        return nullptr;
    }

    void Circuit::computeOutput(std::size_t tick)
    {
        for (auto &component : _components)
        {
            if (component.get()->getType() == CT_OUTPUT)
            {
                component->compute(tick, 1);
            }

            if (component.get()->getType() == CT_LOGER)
            {
                component->compute(tick, 10);
            }
        }
    }

    void Circuit::simulate(std::size_t tick)
    {
        for (const auto &component : _components)
        {
            if (component.get()->getType() == CT_INPUT)
            {
                InputComponent *input = (InputComponent *)component.get();
                input->setValue(input->getQueue());
            }
        }
        computeOutput(tick);
    }

    void Circuit::display() const
    {
        std::cout << "input(s):" << std::endl;
        for (const auto &component : _components)
        {
            if (component.get()->getType() == CT_INPUT)
            {
                InputComponent *input = (InputComponent *)component.get();
                std::cout << "  " << input->getName() << ": " << input->getValue() << std::endl;
            }
            if (component.get()->getType() == CT_CLOCK)
            {
                ClockComponent *clock = (ClockComponent *)component.get();
                std::cout << "  " << clock->getName() << ": " << clock->getTristate() << std::endl;
            }
        }
        std::cout << "output(s):" << std::endl;
        for (const auto &component : _components)
        {
            if (component.get()->getType() == CT_OUTPUT)
            {
                OutputComponent *output = (OutputComponent *)component.get();
                std::cout << "  " << output->getName() << ": " << output->getValue() << std::endl;
            }
        }
    }

    void Circuit::setupLink()
    {
        for (const auto &link : _links)
        {
            IComponent *a = getComponent(std::get<0>(link));
            IComponent *b = getComponent(std::get<3>(link));

            if (a && b)
            {
                a->setLink((size_t)(std::get<2>(link)), *b, (size_t)(std::get<5>(link)));
                b->setLink((size_t)(std::get<5>(link)), *a, (size_t)(std::get<2>(link)));
            }
        }
    }

    bool Circuit::setComponentValue(std::string name, int value)
    {
        for (const auto &component : _components)
        {
            if (component.get()->getName() == name)
            {
                if (component.get()->getType() == CT_INPUT)
                {
                    InputComponent *input = (InputComponent *)component.get();

                    input->setQueue((Tristate)value);

                    return true;
                }
                else if (component.get()->getType() == CT_CLOCK)
                {
                    ClockComponent *clock = (ClockComponent *)component.get();

                    clock->setQueue((Tristate)value);

                    return true;
                }
                else
                {
                    std::cerr << "This component is not an input component.\n";
                    return true;
                }
            }
        }

        return false;
    }
}
