/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IRenderer
*/

#pragma once

#include "renderer/Color.hpp"

#include <cstdint>
#include <string>
#include <unordered_map>

namespace renderer
{
    /**
     * Supported keys for input handling
     * Left, Right, Up, Down arrow keys
     * Space and Escape keys
     */
    enum class Key
    {
        Left,
        Right,
        Up,
        Down,
        Space,
        Escape,
        A,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Key0,
        Key1,
        Key2,
        Key3,
        Key4,
        Key5,
        Key6,
        Key7,
        Key8,
        Key9,
        F1,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        Enter,
        Shift,
        Ctrl,
        Alt,
        Tab,
        Backspace
    };

    enum class ControllerButton
    {
        ButtonA,
        ButtonB,
        ButtonX,
        ButtonY,
        ButtonMap,
        ButtonMenu,
        ArrowUp,
        ArrowDown,
        ArrowLeft,
        ArrowRight
    };

    /**
     * Renderer configuration structure
     * width, height   window dimensions
     * title           window title
     * target_fps     target frames per second
     */
    struct Config
    {
        int         width{1920}, height{1080};
        std::string title{"R-Type Renderer"};
        int         target_fps{60};
    };

    /**
     * Rectangle structure (integer coordinates)
     * x, y     position
     * w, h     dimensions
     */
    struct RectI
    {
        int x{0}, y{0}, w{0}, h{0};
    };

    /**
     * Texture handle structure
     * id    internal texture ID (index in the renderer's texture pool)
     * -1 if invalid
     */
    struct TextureHandle
    {
        int id{-1};
    };

    /**
     * Abstract renderer interface
     * Defines the methods that any concrete renderer implementation must provide
     */
    class IRenderer
    {
      public:
        virtual ~IRenderer() = default;

        virtual float beginFrame()         = 0;
        virtual void  clear(uint32_t rgba) = 0;

        virtual void drawTexture(TextureHandle tex, float x, float y, float width, float height, uint32_t rgba = 0xFFFFFFFF) = 0;
        virtual void drawRect(float x, float y, float rot, float w, float h, float scale, uint32_t rgba)                     = 0;
        virtual void drawSprite(TextureHandle tex, RectI src, float x, float y, float rot, float scale, uint32_t rgba)       = 0;

        virtual void endFrame() = 0;

        virtual bool shouldClose() const    = 0;
        virtual bool isKeyDown(Key k) const = 0;
        virtual bool isControllerButtonDown(ControllerButton button) const = 0;

        virtual void requestClose() = 0;

        virtual TextureHandle loadTexture(const std::string& path) = 0;
        virtual void          unloadTexture(TextureHandle tex)     = 0;

        virtual TextureHandle loadColorblindTexture(const std::string& basePath) = 0;
        virtual TextureHandle loadColorblindMode(const std::string& basePath) = 0;

        virtual void drawGui() = 0;

        virtual bool drawButton(float x, float y, float width, float height, const std::string& text,
                                uint32_t normalColor = 0x333333FF, uint32_t hoverColor = 0x666666FF,
                                uint32_t textColor = 0xFFFFFFFF, int fontSize = 15) = 0;

        virtual float drawSlider(float x, float y, float width, float height, float value,
                                 float minValue, float maxValue, const std::string& label = "",
                                 uint32_t sliderColor = 0x666666FF, uint32_t knobColor = 0xAAAAAAFF,
                                 uint32_t textColor = 0xFFFFFFFF, int fontSize = 15) = 0;

        virtual Key         getAnyKeyPressed()                         = 0;
        virtual std::string getKeyName(Key key)                        = 0;
        virtual Key         getKeyFromName(const std::string& keyName) = 0;

        virtual void setColorblindMode(int mode) = 0;         // (0=Normal, 1=Deuteranopia, 2=Protanopia, 3=Tritanopia)
        virtual int  getColorblindMode() const = 0;

        virtual bool isMouseOver(float x, float y, float width, float height) = 0;
        virtual bool isControllerConnected() const = 0;
        virtual float getControllerAxisValue(int axis) const  = 0;

        // rayGUI wrappers for UI elements
        virtual void drawProgressBar(float x, float y, float width, float height, float value, float min, float max) = 0;
        virtual void drawRectangle(float x, float y, float width, float height, const Color& color)                  = 0;
        virtual void drawText(const char* text, float x, float y, int fontSize, const Color& color)                  = 0;
        virtual void drawCenteredText(const char* text, int x_size, float y, int fontSize, const Color& color)       = 0;
        virtual void drawLabel(const char* text, float x, float y, float width, float height)                        = 0;
    };
} // namespace renderer