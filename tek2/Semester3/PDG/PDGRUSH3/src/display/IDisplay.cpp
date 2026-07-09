/*
** EPITECH PROJECT, 2024
** Rush03
** File description:
** IDisplay.cpp
*/

#include "IDisplay.hpp"
#include <iostream>

void IDisplay::displayHandleEvent(Key key)
{
    switch (key) {
        case RIGHT:
            if (_displayDetails) { return; }
            std::swap(_modules[selectedModule], _modules[(selectedModule + 1) % 7]);
            selectedModule = selectedModule + 1 > 6 ? 0 : selectedModule + 1;
            break;
        case LEFT:
            if (_displayDetails) { return; }
            std::swap(_modules[selectedModule], _modules[selectedModule - 1 < 0 ? 6 : selectedModule - 1]);
            selectedModule = selectedModule - 1 < 0 ? 6 : selectedModule - 1;
            break;
        case UP:
            if (_displayDetails) { return; }
            selectedModule = selectedModule - 1 < 0 ? 6 : selectedModule - 1;
            break;
        case DOWN:
            if (_displayDetails) { return; }
            selectedModule = selectedModule + 1 > 6 ? 0 : selectedModule + 1;
            break;
        case CLOSE:
            if (_displayDetails) { return; }
            _modules[selectedModule]->toggle();
            break;
        case DETAILS:
            if (_modules[selectedModule]->hasDetails()) {
                _displayDetails = !_displayDetails;
                _modules[selectedModule]->displayDetails(_displayDetails);
            }
            break;
    }
}