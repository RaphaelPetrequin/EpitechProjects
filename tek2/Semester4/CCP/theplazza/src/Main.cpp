/*
** EPITECH PROJECT, 2024
** Plazza
** File description:
** Main.cpp
*/

#include <iostream>
#include <sstream>
#include <cstdlib>
#include <stdexcept>
#include <limits>
#include "Reception.hpp"
#include "Logger.hpp"

bool isFullyParsed(std::stringstream& ss)
{
    return ss.rdbuf()->in_avail() == 0;
}

int main(int argc, char* argv[])
{
    if (argc != 4)
    {
        std::cerr << "Usage: " << argv[0] << " <cooking_time (float)> <cooks_per_kitchen (uint)> <refill_time (uint)>" << std::endl;
        return 84;
    }

    Logger::Init("log");

    try
    {
        float cookingTimeMultiplier;
        uint cooksPerKitchen;
        uint refillTime;

        std::stringstream ss1(argv[1]);
        if (!(ss1 >> cookingTimeMultiplier) || cookingTimeMultiplier <= 0.0f || !isFullyParsed(ss1))
        {
            throw std::invalid_argument("Invalid cooking time (must be a positive float).");
        }

        std::stringstream ss2(argv[2]);
        int cooksTemp;
        if (!(ss2 >> cooksTemp) || cooksTemp <= 0 || !isFullyParsed(ss2))
        {
            throw std::invalid_argument("Invalid cooks per kitchen (must be a positive integer).");
        }
        cooksPerKitchen = static_cast<uint>(cooksTemp);

        std::stringstream ss3(argv[3]);
        int refillTemp;
        if (!(ss3 >> refillTemp) || refillTemp <= 0 || !isFullyParsed(ss3))
        {
            throw std::invalid_argument("Invalid refill time (must be a positive integer).");
        }
        refillTime = static_cast<uint>(refillTemp);

        Plazza::Reception reception(cookingTimeMultiplier, cooksPerKitchen, refillTime);
        reception.Run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    return 0;
}
