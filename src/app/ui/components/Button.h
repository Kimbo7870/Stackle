#pragma once
#include <string>
#include <functional>
#include "raylib.h"

namespace app::ui {

enum class TextAlignment {
    LEFT,
    CENTER,
    RIGHT
};


class Button {
    public:
        Button(float x, float y, float width, float height, const std::string& text, std::function<void()> onClick = nullptr);

        void update();
        void render() const;

        // Public Setter Methods
        void setText(const std::string& text);
        void setPosition(float x, float y);
        void setSize(float width, float height);
        void setOnClick(std::function<void()> onClick);

        void setCornerRadius(float radius) { _cornerRadius = radius; }
        void setFontSize(int size) { _fontSize = size; }
        void setPadding(float padding) { _padding = padding; }
        void setTextAlignment(TextAlignment alignment) { _textAlignment = alignment; }

        void setBackgroundColor(Color color) { _bgColor = color; }
        void setHoverColor(Color color) { _hoverColor = color; }
        void setPressedColor(Color color) { _pressedColor = color; }
        void setTextColor(Color color) { _textColor = color; }

        // Public Getter Methods
        Rectangle getRect() const { return _rect; }
        bool isHovered() const { return _isHovered; }
    private:
        Rectangle _rect;
        std::string _text;
        std::function<void()> _onClick;

        float _cornerRadius = 22.0f;
        float _padding = 12.0f;
        int _fontSize = 20;
        TextAlignment _textAlignment = TextAlignment::CENTER;
        
        Color _bgColor = {255, 255, 255, 33};         // white, semi-transparent
        Color _hoverColor = {255, 255, 255, 150};      // white, more opaque on hover
        Color _pressedColor = {200, 200, 200, 180};    // slightly gray, pressed
        Color _textColor = {255, 255, 255, 255};          // white

        bool _isHovered = false;
        bool _wasPressed = false;
};
}
