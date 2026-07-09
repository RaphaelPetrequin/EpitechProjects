/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Event
*/

#pragma once

enum class EventType
{
    QUIT,
    KEY_PRESSED,
    KEY_RELEASED,
    SWITCH_GRAPHICS,
    SWITCH_GAMES,
    UNDEFINED,
};

enum class KeyCode
{
    UP_ARROW,
    DOWN_ARROW,
    LEFT_ARROW,
    RIGHT_ARROW,
    SPACE,
    ENTER,
    COMMA,
    TYPING,
    UNDEFINED,
};

class Event
{
    protected:
        EventType _type;
        KeyCode _keyCode;
        char _key;

    public:
        Event(EventType type = EventType::UNDEFINED, KeyCode keyCode = KeyCode::UNDEFINED, char key = 0) {_type = type; _keyCode = keyCode; _key = key;}
        KeyCode getKeyCode() const { return _keyCode; }
        EventType getType() const { return _type; }
        char getKey() const { return _key; }
};
