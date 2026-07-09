/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Renderer.cpp
*/


#define RAYLIB_NO_WINDOWS_H

#ifdef _WIN32
    #pragma warning(push)
    #pragma warning(disable : 4244)
#endif


#include "raylib.h"
#include "renderer/RaylibRenderer.hpp"

#include "renderer/Color.hpp"
#include "game/audio/Audio.hpp"
#include <iostream>

#include <cassert>
#include <map>
#include <vector>

#define RAYGUI_IMPLEMENTATION
#include "renderer/RayGUI.hpp"

namespace renderer
{
    static ::Color toRaylibColor(const renderer::Color& c)
    {
        return ::Color{c.r, c.g, c.b, c.a};
    }

    /**
     * Convert a Key enum value to the corresponding raylib key code
     * @param k Key enum value
     * @return Corresponding raylib key code
     */
    static int toRayKey(Key k)
    {
        static const std::map<Key, int> keyMap = {
            // Arrow keys
            {Key::Left, KEY_LEFT},
            {Key::Right, KEY_RIGHT},
            {Key::Up, KEY_UP},
            {Key::Down, KEY_DOWN},
            // Letters
            {Key::A, KEY_A},
            {Key::B, KEY_B},
            {Key::C, KEY_C},
            {Key::D, KEY_D},
            {Key::E, KEY_E},
            {Key::F, KEY_F},
            {Key::G, KEY_G},
            {Key::H, KEY_H},
            {Key::I, KEY_I},
            {Key::J, KEY_J},
            {Key::K, KEY_K},
            {Key::L, KEY_L},
            {Key::M, KEY_M},
            {Key::N, KEY_N},
            {Key::O, KEY_O},
            {Key::P, KEY_P},
            {Key::Q, KEY_Q},
            {Key::R, KEY_R},
            {Key::S, KEY_S},
            {Key::T, KEY_T},
            {Key::U, KEY_U},
            {Key::V, KEY_V},
            {Key::W, KEY_W},
            {Key::X, KEY_X},
            {Key::Y, KEY_Y},
            {Key::Z, KEY_Z},
            // Numbers
            {Key::Key0, KEY_ZERO},
            {Key::Key1, KEY_ONE},
            {Key::Key2, KEY_TWO},
            {Key::Key3, KEY_THREE},
            {Key::Key4, KEY_FOUR},
            {Key::Key5, KEY_FIVE},
            {Key::Key6, KEY_SIX},
            {Key::Key7, KEY_SEVEN},
            {Key::Key8, KEY_EIGHT},
            {Key::Key9, KEY_NINE},
            // Function keys
            {Key::F1, KEY_F1},
            {Key::F2, KEY_F2},
            {Key::F3, KEY_F3},
            {Key::F4, KEY_F4},
            {Key::F5, KEY_F5},
            {Key::F6, KEY_F6},
            {Key::F7, KEY_F7},
            {Key::F8, KEY_F8},
            {Key::F9, KEY_F9},
            {Key::F10, KEY_F10},
            {Key::F11, KEY_F11},
            {Key::F12, KEY_F12},
            // Special keys
            {Key::Space, KEY_SPACE},
            {Key::Escape, KEY_ESCAPE},
            {Key::Enter, KEY_ENTER},
            {Key::Shift, KEY_LEFT_SHIFT},
            {Key::Ctrl, KEY_LEFT_CONTROL},
            {Key::Alt, KEY_LEFT_ALT},
            {Key::Tab, KEY_TAB},
            {Key::Backspace, KEY_BACKSPACE}};

        auto it = keyMap.find(k);
        return (it != keyMap.end()) ? it->second : 0;
    }

    static int toRayControllerButton(ControllerButton button)
    {
        static const std::map<ControllerButton, int> buttonMap = {
            {ControllerButton::ButtonA,    GAMEPAD_BUTTON_RIGHT_FACE_DOWN},
            {ControllerButton::ButtonB,    GAMEPAD_BUTTON_RIGHT_FACE_RIGHT},
            {ControllerButton::ButtonX,    GAMEPAD_BUTTON_RIGHT_FACE_LEFT},
            {ControllerButton::ButtonY,    GAMEPAD_BUTTON_RIGHT_FACE_UP},
            {ControllerButton::ButtonMap,  GAMEPAD_BUTTON_LEFT_TRIGGER_1},
            {ControllerButton::ButtonMenu, GAMEPAD_BUTTON_RIGHT_TRIGGER_1},
            {ControllerButton::ArrowUp,    GAMEPAD_BUTTON_LEFT_FACE_UP},
            {ControllerButton::ArrowDown,  GAMEPAD_BUTTON_LEFT_FACE_DOWN},
            {ControllerButton::ArrowLeft,  GAMEPAD_BUTTON_LEFT_FACE_LEFT},
            {ControllerButton::ArrowRight, GAMEPAD_BUTTON_LEFT_FACE_RIGHT}};

        auto it = buttonMap.find(button);
        return (it != buttonMap.end()) ? it->second : -1;
    }

    /**
     * Private implementation details of the Renderer (PIMPL pattern)
     * cfg         configuration used to initialize the renderer
     * textures    simple texture pool (index = TextureHandle.id)
     */
    struct RaylibRenderer::Impl
    {
        Config cfg;
        // simple pool de textures
        std::vector<Texture2D> textures; // index = TextureHandle.id
        bool                   exitRequested{false};
        // UI assets
        TextureHandle uiButtonTexture{-1};
        bool          uiButtonTextureTriedLoad{false};
        // Colorblind mode: 0=Normal, 1=Deuteranopia, 2=Protanopia, 3=Tritanopia
        int           colorblindMode{0};
    };

    /**
     * Constructor
     * @param cfg Renderer configuration
     */
    RaylibRenderer::RaylibRenderer(const Config& cfg)
    {
        impl_      = new Impl{};
        impl_->cfg = cfg;
        SetConfigFlags(FLAG_VSYNC_HINT);
        InitWindow(cfg.width, cfg.height, cfg.title.c_str());
        SetTargetFPS(cfg.target_fps);
        SetExitKey(0); // disable escape key handling
#ifndef SERVER_MODE
        if (!IsAudioDeviceReady())
        {
            InitAudioDevice();
        }
#endif
    }

    /**
     * Destructor
     */
    RaylibRenderer::~RaylibRenderer()
    {
#ifndef SERVER_MODE
        if (IsAudioDeviceReady())
        {
            CloseAudioDevice();
        }
#endif
        delete impl_;
    }

    /**
     * Begin a new frame and return the delta time since last frame
     * @return Delta time in seconds
     */
    float RaylibRenderer::beginFrame()
    {
        BeginDrawing();
        return GetFrameTime();
    }

    /**
     * Clear the screen with the given color
     * @param rgba Color in 0xRRGGBBAA format
     */
    void RaylibRenderer::clear(uint32_t rgba)
    {
        ClearBackground(toRaylibColor(renderer::Color::toColor(rgba)));
    }

    /**
     * Draw a filled rectangle with the given parameters
     * @param x X position
     * @param y Y position
     * @param rot Rotation in degrees
     * @param w Width
     * @param h Height
     * @param scale Scaling factor
     * @param rgba Color in 0xRRGGBBAA format
     */
    void RaylibRenderer::drawRect(float x, float y, float rot, float w, float h, float scale, uint32_t rgba)
    {
        Rectangle dst{x, y, w * scale, h * scale};
        Vector2   origin{w * scale / 2, h * scale / 2};
        DrawRectanglePro(dst, origin, rot, toRaylibColor(renderer::Color::toColor(rgba)));
    }

    /**
     * Draw a sprite from a texture with the given parameters
     * @param tex Texture handle
     * @param src Source rectangle in the texture
     * @param x X position
     * @param y Y position
     * @param rot Rotation in degrees
     * @param scale Scaling factor
     * @param rgba Color in 0xRRGGBBAA format
     */
    void RaylibRenderer::drawSprite(TextureHandle tex, RectI src, float x, float y, float rot, float scale, uint32_t rgba)
    {
        if (tex.id < 0 || tex.id >= (int) impl_->textures.size())
        {
            return;
        }

        const Texture2D& t = impl_->textures[tex.id];

        Rectangle srcR{(float) src.x, (float) src.y, (float) src.w, (float) src.h};
        Rectangle dstR{x, y, srcR.width * scale, srcR.height * scale};
        Vector2   origin{dstR.width / 2, dstR.height / 2};
        DrawTexturePro(t, srcR, dstR, origin, rot, toRaylibColor(renderer::Color::toColor(rgba)));
    }

    /**
     * Draw a texture at the given position with specified width, height, and color tint
     * @param tex Texture handle
     * @param x X position
     * @param y Y position
     * @param width Width to draw
     * @param height Height to draw
     * @param rgba Color tint in 0xRRGGBBAA format
     */
    void RaylibRenderer::drawTexture(TextureHandle tex, float x, float y, float width, float height, uint32_t rgba)
    {
        if (tex.id < 0 || tex.id >= (int) impl_->textures.size())
            return;

        const Texture2D& t = impl_->textures[tex.id];
        if (t.id == 0)
            return;

        Rectangle src{0.0f, 0.0f, (float) t.width, (float) t.height};
        Rectangle dst{x, y, width, height};
        Vector2   origin{0.0f, 0.0f};
        DrawTexturePro(t, src, dst, origin, 0.0f, toRaylibColor(renderer::Color::toColor(rgba)));
    }

    /**
     * End the current frame and present the rendered content to the screen
     */
    void RaylibRenderer::endFrame()
    {
        EndDrawing();
    }

    /**
     * Check if the window should close (user requested close or ESC pressed)
     * @return true if the window should close, false otherwise
     */
    bool RaylibRenderer::shouldClose() const
    {
        return WindowShouldClose() || impl_->exitRequested;
    }

    /**
     * Check if a specific key is currently pressed
     * @param k Key to check
     * @return true if the key is pressed, false otherwise
     */
    bool RaylibRenderer::isKeyDown(Key k) const
    {
        return IsKeyDown(toRayKey(k));
    }

    /**
     * Check if a specific key is currently pressed
     * @param k Key to check
     * @return true if the key is pressed, false otherwise
     */
    bool RaylibRenderer::isControllerButtonDown(ControllerButton button) const
    {
        return IsGamepadButtonDown(0, toRayControllerButton(button));
    }

    /**
     * Request the renderer to close the window
     */
    void RaylibRenderer::requestClose()
    {
        impl_->exitRequested = true;
    }

    /**
     * Load a texture from a file path and return a handle to it
     * @param path Path to the image file
     * @return TextureHandle referencing the loaded texture, or -1 on failure
     */
    TextureHandle RaylibRenderer::loadTexture(const std::string& path)
    {
        Texture2D t = LoadTexture(path.c_str());
        if (t.id == 0)
        {
            return TextureHandle{-1};
        }
        // Find an available slot or append at the end
        for (int i = 0; i < (int) impl_->textures.size(); ++i)
        {
            if (impl_->textures[i].id == 0)
            {
                impl_->textures[i] = t;
                return TextureHandle{i};
            }
        }
        impl_->textures.push_back(t);
        return TextureHandle{(int) impl_->textures.size() - 1};
    }

    /**
     * Unload a texture and free its resources
     * @param tex Texture handle to unload
     */
    void RaylibRenderer::unloadTexture(TextureHandle tex)
    {
        if (tex.id < 0 || tex.id >= (int) impl_->textures.size())
        {
            return;
        }

        if (impl_->textures[tex.id].id != 0)
        {
            UnloadTexture(impl_->textures[tex.id]);
            impl_->textures[tex.id].id = 0;
        }
    }

    /**
     * Load a texture with colorblind mode suffix automatically applied
     * @param basePath Base path without extension (e.g., "assets/background/menus/bg_settings")
     * @return TextureHandle referencing the loaded texture with appropriate colorblind suffix
     */
    TextureHandle RaylibRenderer::loadColorblindTexture(const std::string& basePath)
    {
        std::string suffix = "";
        if (impl_->colorblindMode == 1) suffix = "_d";      // Deuteranopia
        else if (impl_->colorblindMode == 2) suffix = "_p"; // Protanopia
        else if (impl_->colorblindMode == 3) suffix = "_t"; // Tritanopia
        // else None

        std::string fullPath = basePath + suffix + ".png";
        return loadTexture(fullPath);
    }

    /**
     * Load a colorblind mode configuration file
     * @param basePath Base path without extension (e.g., "assets/colorblind/mode")
     * @return TextureHandle referencing the loaded configuration file with appropriate colorblind suffix
     */
    TextureHandle RaylibRenderer::loadColorblindMode(const std::string& basePath)
    {
        std::string suffix = "";
        if (impl_->colorblindMode == 1) suffix = "_d";      // Deuteranopia
        else if (impl_->colorblindMode == 2) suffix = "_p"; // Protanopia
        else if (impl_->colorblindMode == 3) suffix = "_t"; // Tritanopia
        // else None

        std::string fullPath = basePath + suffix + ".cfg";
        return loadTexture(fullPath);
    }

    /**
     * Draw a simple GUI for testing purposes
     */
    void RaylibRenderer::drawGui()
    {
        static bool showSettingsModal = false;

        if (drawButton(50, 60, 120, 40, "SETTINGS"))
        {
            showSettingsModal = true;
        }
    }

    /**
     * Simple button function without texture (fallback)
     * @param x X position
     * @param y Y position
     * @param width Button width
     * @param height Button height
     * @param text Button label
     * @param normalColor Color when not hovered (0xRRGGBBAA)
     * @param hoverColor Color when hovered (0xRRGGBBAA)
     * @param textColor Text color (0xRRGGBBAA)
     * @param fontSize Font size for the button label
     * @return true if the button was clicked, false otherwise
     */
    bool RaylibRenderer::drawSimpleButton(float x, float y, float width, float height, const std::string& text,
                                          uint32_t normalColor, uint32_t hoverColor, uint32_t textColor, int fontSize)
    {
        Rectangle buttonRect = {x, y, width, height};
        Vector2   mousePos   = GetMousePosition();
        bool      isHovered  = CheckCollisionPointRec(mousePos, buttonRect);
        bool      isClicked  = isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        // Play hover sound when button is hovered (only once per hover event)
        static std::map<std::string, bool> buttonHoverStates;
        std::string buttonId = std::to_string((int)x) + "_" + std::to_string((int)y) + "_" + std::to_string((int)width) + "_" + std::to_string((int)height);

        // Draw background
        renderer::Color bgColor = isHovered ? renderer::Color::toColor(hoverColor) : renderer::Color::toColor(normalColor);
        DrawRectangleRec(buttonRect, toRaylibColor(bgColor));

        // Draw text
        Vector2 textSize = MeasureTextEx(GetFontDefault(), text.c_str(), fontSize, 1);
        float   textX    = x + (width - textSize.x) / 2;
        float   textY    = y + (height - textSize.y) / 2;

        renderer::Color txtColor = isHovered ? YELLOW : renderer::Color::toColor(textColor);
        DrawText(text.c_str(), textX, textY, fontSize, toRaylibColor(txtColor));

        // Draw border
        renderer::Color borderColor = isHovered ? YELLOW : WHITE;
        DrawRectangleLinesEx(buttonRect, 2, toRaylibColor(borderColor));

        if (isClicked)
            game::audio::playButton();

        return isClicked;
    }

    /**
     * Button function with texture background
     * @param x X position
     * @param y Y position
     * @param width Button width
     * @param height Button height
     * @param text Button label
     * @param textureHandle Texture handle for the button background
     * @param textColor Text color (0xRRGGBBAA)
     * @param fontSize Font size for the button label
     * @return true if the button was clicked, false otherwise
     */
    bool RaylibRenderer::drawTextureButton(float x, float y, float width, float height, const std::string& text,
                                           TextureHandle textureHandle, uint32_t textColor, int fontSize)
    {
        Rectangle buttonRect = {x, y, width, height};
        Vector2   mousePos   = GetMousePosition();
        bool      isHovered  = CheckCollisionPointRec(mousePos, buttonRect);
        bool      isClicked  = isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        // Play hover sound when button is hovered (only once per hover event)
        static std::map<std::string, bool> buttonHoverStates;
        std::string buttonId = std::to_string((int)x) + "_" + std::to_string((int)y) + "_" + std::to_string((int)width) + "_" + std::to_string((int)height);

        // Draw texture background stretched to fill the entire button area if valid handle
        if (textureHandle.id >= 0 && textureHandle.id < (int) impl_->textures.size())
        {
            const Texture2D& buttonTexture = impl_->textures[textureHandle.id];
            if (buttonTexture.id > 0)
            {
                Rectangle src          = {0.0f, 0.0f, (float) buttonTexture.width, (float) buttonTexture.height};
                Rectangle dst          = {x, y, width, height};
                Vector2   origin       = {0.0f, 0.0f};
                Color     textureColor = isHovered ? Color{255, 255, 255, 200} : Color{255, 255, 255, 255};
                DrawTexturePro(buttonTexture, src, dst, origin, 0.0f, toRaylibColor(textureColor));
            }
        }

        // Draw text
        Vector2 textSize = MeasureTextEx(GetFontDefault(), text.c_str(), fontSize, 1);
        float   textX    = x + (width - textSize.x) / 2;
        float   textY    = y + (height - textSize.y) / 2;

        renderer::Color txtColor = isHovered ? renderer::Color{220, 220, 220, 255} : renderer::Color::toColor(textColor);
        DrawText(text.c_str(), textX, textY, fontSize, toRaylibColor(txtColor));

        // Draw border
        renderer::Color borderColor = isHovered ? renderer::Color{180, 180, 180, 255} : WHITE;
        DrawRectangleLinesEx(buttonRect, 2, toRaylibColor(borderColor));

        if (isClicked)
            game::audio::playButton();

        return isClicked;
    }

    /**
     * Button function that uses a texture if available, else falls back to simple button
     * @param x X position
     * @param y Y position
     * @param width Button width
     * @param height Button height
     * @param text Button label
     * @param normalColor Color when not hovered (0xRRGGBBAA)
     * @param hoverColor Color when hovered (0xRRGGBBAA)
     * @param textColor Text color (0xRRGGBBAA)
     * @param fontSize Font size for the button label
     * @return true if the button was clicked, false otherwise
     */
    bool RaylibRenderer::drawButton(float x, float y, float width, float height, const std::string& text,
                                    uint32_t normalColor, uint32_t hoverColor, uint32_t textColor, int fontSize)
    {
        std::string suffix = "";
        if (impl_->colorblindMode == 1) suffix = "_d";
        else if (impl_->colorblindMode == 2) suffix = "_p"; // Protanopia
        else if (impl_->colorblindMode == 3) suffix = "_t"; // Tritanopia
        // else None

        static int lastLoadedMode = -1;
        if (!impl_->uiButtonTextureTriedLoad || lastLoadedMode != impl_->colorblindMode)
        {
            impl_->uiButtonTextureTriedLoad = true;
            lastLoadedMode = impl_->colorblindMode;

            if (impl_->uiButtonTexture.id >= 0)
            {
                unloadTexture(impl_->uiButtonTexture);
                impl_->uiButtonTexture.id = -1;
            }

            std::string buttonPath = "assets/sprites/menu/button" + suffix + ".png";
            TextureHandle th = loadTexture(buttonPath.c_str());
            if (th.id >= 0)
            {
                impl_->uiButtonTexture = th;
            }
        }

        // If texture is available, use it; else fall back to simple button
        if (impl_->uiButtonTexture.id >= 0)
        {
            return drawTextureButton(x, y, width, height, text, impl_->uiButtonTexture, textColor, fontSize);
        }
        return drawSimpleButton(x, y, width, height, text, normalColor, hoverColor, textColor, fontSize);
    }

    /**
     * Draw a slider UI element and return the updated value
     * @param x X position
     * @param y Y position
     * @param width Slider width
     * @param height Slider height
     * @param value Current value of the slider
     * @param minValue Minimum value of the slider
     * @param maxValue Maximum value of the slider
     * @param label Optional label to display above the slider
     * @param sliderColor Color of the slider track (0xRRGGBBAA)
     * @param knobColor Color of the slider knob (0xRRGGBBAA)
     * @param textColor Color of the label and value text (0xRRGGBBAA)
     * @param fontSize Font size for the label and value text
     * @return Updated value after user interaction
     */
    float RaylibRenderer::drawSlider(float x, float y, float width, float height, float value,
                                     float minValue, float maxValue, const std::string& label,
                                     uint32_t sliderColor, uint32_t knobColor, uint32_t textColor, int fontSize)
    {
        Rectangle sliderRect = {x, y, width, height};
        Vector2   mousePos   = GetMousePosition();
        bool      isHovered  = CheckCollisionPointRec(mousePos, sliderRect);
        bool      isClicked  = isHovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT);

        // Play hover sound when slider is hovered (only once per hover event)
        static std::map<std::string, bool> sliderHoverStates;
        std::string sliderId = std::to_string((int)x) + "_" + std::to_string((int)y) + "_" + std::to_string((int)width) + "_" + std::to_string((int)height);

        // Calculate normalized value (0.0 to 1.0)
        float normalizedValue = (value - minValue) / (maxValue - minValue);
        if (normalizedValue < 0.0f)
            normalizedValue = 0.0f;
        if (normalizedValue > 1.0f)
            normalizedValue = 1.0f;

        // Update value if being dragged
        float newValue = value;
        if (isClicked)
        {
            float relativeX = mousePos.x - x;
            if (relativeX < 0)
                relativeX = 0;
            if (relativeX > width)
                relativeX = width;

            float newNormalizedValue = relativeX / width;
            newValue                 = minValue + newNormalizedValue * (maxValue - minValue);
        }

        // Calculate track position (centered vertically)
        float trackY         = y + height / 2;
        float trackThickness = 4.0f;

        // Draw slider track (line)
        renderer::Color trackColor = isHovered ? renderer::Color::toColor(sliderColor | 0x00000044) : renderer::Color::toColor(sliderColor);
        DrawRectangle(x, trackY - trackThickness / 2, width, trackThickness, toRaylibColor(trackColor));

        // Draw slider fill (left part of the track)
        float           fillWidth = width * normalizedValue;
        renderer::Color fillColor = renderer::Color::toColor(sliderColor | 0x000000AA);
        DrawRectangle(x, trackY - trackThickness / 2, fillWidth, trackThickness, toRaylibColor(fillColor));

        // Calculate knob position
        float knobX      = x + (width * normalizedValue);
        float knobRadius = height / 2 + 2; // Slightly larger than half height

        // Draw knob (circle)
        renderer::Color knobCol = isHovered ? renderer::Color::toColor(knobColor | 0x00000044) : renderer::Color::toColor(knobColor);
        DrawCircle(knobX, trackY, knobRadius, toRaylibColor(knobCol));

        // Draw knob border
        renderer::Color borderColor = isHovered ? YELLOW : WHITE;
        DrawCircleLines(knobX, trackY, knobRadius, toRaylibColor(borderColor));

        // Draw label
        if (!label.empty())
        {
            Vector2 textSize = MeasureTextEx(GetFontDefault(), label.c_str(), fontSize, 1);
            float   textX    = x;
            float   textY    = y - textSize.y - 5;

            DrawText(label.c_str(), textX, textY, fontSize, toRaylibColor(renderer::Color::toColor(textColor)));
        }

        // Draw value text
        char valueText[32];
        snprintf(valueText, sizeof(valueText), "%.0f", newValue);
        int     valueFontSize = fontSize - 2; // Slightly smaller for value
        Vector2 valueTextSize = MeasureTextEx(GetFontDefault(), valueText, valueFontSize, 1);
        float   valueTextX    = x + width - valueTextSize.x;
        float   valueTextY    = y + (height - valueTextSize.y) / 2;

        DrawText(valueText, valueTextX, valueTextY, valueFontSize, toRaylibColor(renderer::Color::toColor(textColor)));

        return newValue;
    }

    /**
     * Get any key that was pressed since the last call
     * @return Key enum value of the pressed key, or -1 if no key was
     */
    Key RaylibRenderer::getAnyKeyPressed()
    {
        int rayKey = GetKeyPressed();
        if (rayKey == 0)
            return static_cast<Key>(-1); // No key pressed

        // Use the existing map by performing a reverse lookup
        static const std::map<Key, int> keyMap = {
            // Arrow keys
            {Key::Left, KEY_LEFT},
            {Key::Right, KEY_RIGHT},
            {Key::Up, KEY_UP},
            {Key::Down, KEY_DOWN},
            // Letters
            {Key::A, KEY_A},
            {Key::B, KEY_B},
            {Key::C, KEY_C},
            {Key::D, KEY_D},
            {Key::E, KEY_E},
            {Key::F, KEY_F},
            {Key::G, KEY_G},
            {Key::H, KEY_H},
            {Key::I, KEY_I},
            {Key::J, KEY_J},
            {Key::K, KEY_K},
            {Key::L, KEY_L},
            {Key::M, KEY_M},
            {Key::N, KEY_N},
            {Key::O, KEY_O},
            {Key::P, KEY_P},
            {Key::Q, KEY_Q},
            {Key::R, KEY_R},
            {Key::S, KEY_S},
            {Key::T, KEY_T},
            {Key::U, KEY_U},
            {Key::V, KEY_V},
            {Key::W, KEY_W},
            {Key::X, KEY_X},
            {Key::Y, KEY_Y},
            {Key::Z, KEY_Z},
            // Numbers
            {Key::Key0, KEY_ZERO},
            {Key::Key1, KEY_ONE},
            {Key::Key2, KEY_TWO},
            {Key::Key3, KEY_THREE},
            {Key::Key4, KEY_FOUR},
            {Key::Key5, KEY_FIVE},
            {Key::Key6, KEY_SIX},
            {Key::Key7, KEY_SEVEN},
            {Key::Key8, KEY_EIGHT},
            {Key::Key9, KEY_NINE},
            // Function keys
            {Key::F1, KEY_F1},
            {Key::F2, KEY_F2},
            {Key::F3, KEY_F3},
            {Key::F4, KEY_F4},
            {Key::F5, KEY_F5},
            {Key::F6, KEY_F6},
            {Key::F7, KEY_F7},
            {Key::F8, KEY_F8},
            {Key::F9, KEY_F9},
            {Key::F10, KEY_F10},
            {Key::F11, KEY_F11},
            {Key::F12, KEY_F12},
            // Special keys
            {Key::Space, KEY_SPACE},
            {Key::Escape, KEY_ESCAPE},
            {Key::Enter, KEY_ENTER},
            {Key::Shift, KEY_LEFT_SHIFT},
            {Key::Ctrl, KEY_LEFT_CONTROL},
            {Key::Alt, KEY_LEFT_ALT},
            {Key::Tab, KEY_TAB},
            {Key::Backspace, KEY_BACKSPACE}};

        // Reverse lookup: find which Key matches the raylib key code
        for (const auto& pair : keyMap)
        {
            if (pair.second == rayKey)
            {
                return pair.first;
            }
        }
        return static_cast<Key>(-1);
    }

    /**
     * Get the display name of a Key enum value
     * @param key Key enum value
     * @return Display name of the key, or "UNKNOWN" if not found
     */
    std::string RaylibRenderer::getKeyName(Key key)
    {
        static const std::map<Key, std::string> keyNames = {
            // Arrow keys
            {Key::Left, "LEFT"},
            {Key::Right, "RIGHT"},
            {Key::Up, "UP"},
            {Key::Down, "DOWN"},
            // Letters
            {Key::A, "A"},
            {Key::B, "B"},
            {Key::C, "C"},
            {Key::D, "D"},
            {Key::E, "E"},
            {Key::F, "F"},
            {Key::G, "G"},
            {Key::H, "H"},
            {Key::I, "I"},
            {Key::J, "J"},
            {Key::K, "K"},
            {Key::L, "L"},
            {Key::M, "M"},
            {Key::N, "N"},
            {Key::O, "O"},
            {Key::P, "P"},
            {Key::Q, "Q"},
            {Key::R, "R"},
            {Key::S, "S"},
            {Key::T, "T"},
            {Key::U, "U"},
            {Key::V, "V"},
            {Key::W, "W"},
            {Key::X, "X"},
            {Key::Y, "Y"},
            {Key::Z, "Z"},
            // Numbers
            {Key::Key0, "0"},
            {Key::Key1, "1"},
            {Key::Key2, "2"},
            {Key::Key3, "3"},
            {Key::Key4, "4"},
            {Key::Key5, "5"},
            {Key::Key6, "6"},
            {Key::Key7, "7"},
            {Key::Key8, "8"},
            {Key::Key9, "9"},
            // Function keys
            {Key::F1, "F1"},
            {Key::F2, "F2"},
            {Key::F3, "F3"},
            {Key::F4, "F4"},
            {Key::F5, "F5"},
            {Key::F6, "F6"},
            {Key::F7, "F7"},
            {Key::F8, "F8"},
            {Key::F9, "F9"},
            {Key::F10, "F10"},
            {Key::F11, "F11"},
            {Key::F12, "F12"},
            // Special keys
            {Key::Space, "SPACE"},
            {Key::Escape, "ESCAPE"},
            {Key::Enter, "ENTER"},
            {Key::Shift, "SHIFT"},
            {Key::Ctrl, "CTRL"},
            {Key::Alt, "ALT"},
            {Key::Tab, "TAB"},
            {Key::Backspace, "BACKSPACE"}};

        auto it = keyNames.find(key);
        return (it != keyNames.end()) ? it->second : "UNKNOWN";
    }

    /**
     * Get the Key enum value from a display name
     * @param keyName Display name of the key
     * @return Corresponding Key enum value, or -1 if not found
     */
    Key RaylibRenderer::getKeyFromName(const std::string& keyName)
    {
        static const std::map<std::string, Key> nameToKey = {
            // Arrow keys
            {"LEFT", Key::Left},
            {"RIGHT", Key::Right},
            {"UP", Key::Up},
            {"DOWN", Key::Down},
            // Letters
            {"A", Key::A},
            {"B", Key::B},
            {"C", Key::C},
            {"D", Key::D},
            {"E", Key::E},
            {"F", Key::F},
            {"G", Key::G},
            {"H", Key::H},
            {"I", Key::I},
            {"J", Key::J},
            {"K", Key::K},
            {"L", Key::L},
            {"M", Key::M},
            {"N", Key::N},
            {"O", Key::O},
            {"P", Key::P},
            {"Q", Key::Q},
            {"R", Key::R},
            {"S", Key::S},
            {"T", Key::T},
            {"U", Key::U},
            {"V", Key::V},
            {"W", Key::W},
            {"X", Key::X},
            {"Y", Key::Y},
            {"Z", Key::Z},
            // Numbers
            {"0", Key::Key0},
            {"1", Key::Key1},
            {"2", Key::Key2},
            {"3", Key::Key3},
            {"4", Key::Key4},
            {"5", Key::Key5},
            {"6", Key::Key6},
            {"7", Key::Key7},
            {"8", Key::Key8},
            {"9", Key::Key9},
            // Function keys
            {"F1", Key::F1},
            {"F2", Key::F2},
            {"F3", Key::F3},
            {"F4", Key::F4},
            {"F5", Key::F5},
            {"F6", Key::F6},
            {"F7", Key::F7},
            {"F8", Key::F8},
            {"F9", Key::F9},
            {"F10", Key::F10},
            {"F11", Key::F11},
            {"F12", Key::F12},
            // Special keys
            {"SPACE", Key::Space},
            {"ESCAPE", Key::Escape},
            {"ENTER", Key::Enter},
            {"SHIFT", Key::Shift},
            {"CTRL", Key::Ctrl},
            {"ALT", Key::Alt},
            {"TAB", Key::Tab},
            {"BACKSPACE", Key::Backspace}};

        auto it = nameToKey.find(keyName);
        return (it != nameToKey.end()) ? it->second : static_cast<Key>(-1);
    }


    /*
     * Check if a controller is connected
     */
    bool RaylibRenderer::isControllerConnected() const
    {
        return IsGamepadAvailable(0); // Check if gamepad 0 is connected
    }

    /*
     * Get the value of a controller axis
     */
    float RaylibRenderer::getControllerAxisValue(int axis) const
    {
      bool available = IsGamepadAvailable(0);
      float val = 0.0f;

      if (available) {
          val = GetGamepadAxisMovement(0, axis);
      }
      return val;
    }

    /*
     * Draw a progress bar
     */
    void RaylibRenderer::drawProgressBar(float x, float y, float width, float height, float value, float min, float max)
    {
        Rectangle bounds = {x, y, width, height};
        GuiProgressBar(bounds, "", "", &value, min, max);
    }

    /*
     * Draw a rectangle with border
     */
    void RaylibRenderer::drawRectangle(float x, float y, float width, float height, const Color& color)
    {
        Rectangle rect     = {x, y, width, height};
        ::Color   darkGray = {80, 80, 80, 255}; // Create raylib DARKGRAY equivalent
        GuiDrawRectangle(rect, 1, darkGray, toRaylibColor(color));
    }

    /*
     * Draw text at the specified position
     */
    void RaylibRenderer::drawText(const char* text, float x, float y, int fontSize, const Color& color)
    {
        DrawText(text, (int) x, (int) y, fontSize, toRaylibColor(color));
    }

    /*
     * Draw text centered in the middle of the screen
     */
    void RaylibRenderer::drawCenteredText(const char* text, int x_size, float y, int fontSize, const Color& color)
    {
        float textWidth = MeasureText(text, fontSize);
        DrawText(text, (x_size - textWidth) / 2, (int) y, fontSize, toRaylibColor(color));
    }

    /*
     * Draw a label (text inside a rectangle)
     */
    void RaylibRenderer::drawLabel(const char* text, float x, float y, float width, float height)
    {
        Rectangle bounds = {x, y, width, height};
        GuiLabel(bounds, text);
    }

    /**
     * Set the colorblind mode for UI rendering
     * @param mode Colorblind mode (0=Normal, 1=Deuteranopia, 2=Protanopia, 3=Tritanopia)
     */
    void RaylibRenderer::setColorblindMode(int mode)
    {
        if (mode < 0 || mode > 3)
            return; // Invalid ignore
        impl_->colorblindMode = mode;
    }

    /**
     * Get the current colorblind mode
     * @return Current colorblind mode (0=Normal, 1=Deuteranopia, 2=Protanopia, 3=Tritanopia)
     */
    int RaylibRenderer::getColorblindMode() const
    {
        return impl_->colorblindMode;
    }

    bool RaylibRenderer::isMouseOver(float x, float y, float width, float height)
    {
        Vector2 mousePos = GetMousePosition();
        return (mousePos.x >= x && mousePos.x <= x + width &&
                mousePos.y >= y && mousePos.y <= y + height);
    }
} // namespace renderer

#ifdef _WIN32
#pragma warning(pop)
#endif
