/*
** EPITECH PROJECT, 2025
** B-PDG-300-STG-3-1-PDGD06-raphael.petrequin
** File description:
** StupidUnitConverter.cpp
*/

#include <iostream>
#include <sstream>
#include <iomanip>

void unitConverter(double temperature, std::string scale)
{
    std::cout << std::fixed << std::setprecision(3);

    if (scale == "Celsius") {
        double fahrenheit = (temperature * 9.0 / 5.0) + 32;
        std::cout << std::setw(16) << std::right << fahrenheit << std::setw(16) << " Fahrenheit" << std::endl;

    } else if (scale == "Fahrenheit") {
        double celsius = 5.0 / 9.0 * (temperature - 32);
        std::cout << std::setw(16) << std::right << celsius << std::setw(16) << " Celsius" << std::endl;
    }
}

int main()
{
    std::string line;

    while (std::getline(std::cin, line)) {
        std::stringstream ss(line);
        std::string scale;
        double temperature;
        if (!(ss >> temperature >> scale))
            continue;
        unitConverter(temperature, scale);
    }
    return 0;
}
