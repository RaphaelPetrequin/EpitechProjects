/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AccessibilityConfigChangedEvent
*/

#pragma once

namespace game::events
{
    /**
     * Event fired when accessibility configuration changes
     * This allows scenes to react to configuration changes without polling the config file
     */
    struct AccessibilityConfigChangedEvent
    {
        int colorblindModeIndex;
        bool removeBackground;
        bool freezeEnabled;

        AccessibilityConfigChangedEvent(int colorblind, bool removeGfx, bool freezeGfx)
            : colorblindModeIndex(colorblind)
            , removeBackground(removeGfx)
            , freezeEnabled(freezeGfx)
        {}
    };
}
