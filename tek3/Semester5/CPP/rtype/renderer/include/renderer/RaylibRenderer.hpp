/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Renderer.hpp
*/

#pragma once

#include "IRenderer.hpp"

namespace renderer
{

    const renderer::Config serverConfig{1920, 1080, "R-Type Server Renderer", 60};
    const renderer::Config clientConfig{1920, 1080, "R-Type Renderer", 60};

    /**
     * Renderer class: implements IRenderer interface using Raylib
     */
    class RaylibRenderer : public IRenderer
    {
      public:
        RaylibRenderer(const Config& cfg = {});
        ~RaylibRenderer() override;

        float beginFrame() override;
        void  clear(uint32_t rgba) override;

        void drawRect(float x, float y, float rot, float w, float h, float scale, uint32_t rgba) override;
        void drawSprite(TextureHandle tex, RectI src, float x, float y, float rot, float scale, uint32_t rgba) override;
        void drawTexture(TextureHandle tex, float x, float y, float width, float height, uint32_t rgba = 0xFFFFFFFF) override;

        void endFrame() override;

        bool shouldClose() const override;
        bool isKeyDown(Key k) const override;
        bool isControllerButtonDown(ControllerButton button) const override;

        void requestClose() override;

        void drawGui() override;

        bool drawSimpleButton(float x, float y, float width, float height, const std::string& text,
                              uint32_t normalColor = 0x333333FF, uint32_t hoverColor = 0x666666FF,
                              uint32_t textColor = 0xFFFFFFFF, int fontSize = 15);

        bool drawTextureButton(float x, float y, float width, float height, const std::string& text,
                               TextureHandle textureHandle, uint32_t textColor = 0xFFFFFFFF, int fontSize = 15);

        bool drawButton(float x, float y, float width, float height, const std::string& text,
                        uint32_t normalColor = 0x333333FF, uint32_t hoverColor = 0x666666FF,
                        uint32_t textColor = 0xFFFFFFFF, int fontSize = 15) override;

        float drawSlider(float x, float y, float width, float height, float value,
                         float minValue, float maxValue, const std::string& label = "",
                         uint32_t sliderColor = 0x666666FF, uint32_t knobColor = 0xAAAAAAFF,
                         uint32_t textColor = 0xFFFFFFFF, int fontSize = 15) override;

        Key         getAnyKeyPressed() override;
        std::string getKeyName(Key key) override;
        Key         getKeyFromName(const std::string& keyName) override;

        void setColorblindMode(int mode) override;
        int  getColorblindMode() const override;

        bool isMouseOver(float x, float y, float width, float height) override;
        bool isControllerConnected() const override;
        float getControllerAxisValue(int axis) const override;

        TextureHandle loadTexture(const std::string& path) override;
        void          unloadTexture(TextureHandle tex) override;
        TextureHandle loadColorblindTexture(const std::string& basePath) override;
        TextureHandle loadColorblindMode(const std::string& basePath) override;

        // rayGUI wrappers for UI elements
        void drawProgressBar(float x, float y, float width, float height, float value, float min, float max) override;
        void drawRectangle(float x, float y, float width, float height, const Color& color) override;
        void drawText(const char* text, float x, float y, int fontSize, const Color& color) override;
        void drawCenteredText(const char* text, int x_size, float y, int fontSize, const Color& color) override;
        void drawLabel(const char* text, float x, float y, float width, float height) override;

      private:
        struct Impl;
        Impl* impl_;
    };
} // namespace renderer
