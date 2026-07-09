/*
** EPITECH PROJECT, 2024
** NanoTekSpice
** File description:
** LogerComposent.cpp
*/

#include "LogerComponent.hpp"
#include <fstream>

namespace nts
{
    LogerComponent::LogerComponent(const std::string &name) : AComponent(name, CT_LOGER, 10) {}

    Tristate LogerComponent::compute(std::size_t tick, std::size_t pin)
    {
        (void)pin;

        Tristate in1 = getState(tick, 1);
        Tristate in2 = getState(tick, 2);
        Tristate in4 = getState(tick, 3);
        Tristate in8 = getState(tick, 4);
        Tristate in16 = getState(tick, 5);
        Tristate in32 = getState(tick, 6);
        Tristate in64 = getState(tick, 7);
        Tristate in128 = getState(tick, 8);
        Tristate clck = getState(tick, 9);
        Tristate inhibit = getState(tick, 10);

        if (in1 == UNDEFINED || in2 == UNDEFINED || in4 == UNDEFINED || in8 == UNDEFINED
        || in16 == UNDEFINED || in32 == UNDEFINED || in64 == UNDEFINED || in128 == UNDEFINED)
        {
            return UNDEFINED;
        }

        if (clck != TRUE || inhibit == TRUE)
        {
            return UNDEFINED;
        }

        uint8_t byte =
            (in1 == TRUE ? 1 : 0) |
            (in2 == TRUE ? 2 : 0) |
            (in4 == TRUE ? 4 : 0) |
            (in8 == TRUE ? 8 : 0) |
            (in16 == TRUE ? 16 : 0) |
            (in32 == TRUE ? 32 : 0) |
            (in64 == TRUE ? 64 : 0) |
            (in128 == TRUE ? 128 : 0);

        std::ofstream logFile("./log.bin", std::ios::app | std::ios::binary);
        if (logFile.is_open()) {
            logFile.write(reinterpret_cast<const char *>(&byte), 1);
            logFile.close();
        }

        return UNDEFINED;
    }
}