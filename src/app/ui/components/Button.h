/*
 * Button.h
 *
 *  Author: Jan Schweikert
 *
 *      Interactive button UI component with customizable colors, text, and click calls.
 *          - handles hover and pressed states for additonal visual feedback.
 */

#ifndef SRC_APP_UI_COMPONENTS_BUTTON_H_
#define SRC_APP_UI_COMPONENTS_BUTTON_H_

#include <string>
#include <functional>
#include "types.h"
#include "Label.h"
#include "raylib.h"

namespace app::ui {
class Button {
    public:
        Button(float x, float y, float width, float height, const std::string& text, int fontSize, std::function<void()> onClick = nullptr);

        void update();
        void render(const Font& font) const;

        // Public Setter Methods
        void setOnClick(std::function<void()> onClick) { _onClick = onClick; }
        void setFontSize(int size) { _label.setFontSize(size); }
        // void setTextColor(Color color) { _textColor = color; }
        void setTextColor(Color c) { _textColor = c; _label.setColor(c); } 
        void setTextAlignment(TextAlignment alignment);
        void setLabel(const std::string& newText) {_label.setText(newText);}

        void setCornerRadius(float radius) { _cornerRadius = radius; }
        void setBackgroundColor(Color color) { _bgColor = color; }
        void setHoverColor(Color color) { _hoverColor = color; }
        void setPressedColor(Color color) { _pressedColor = color; }

        // Public Getter Methods
        Rectangle getRect() const { return _rect; }
        bool isHovered() const { return _isHovered; }
        Color getTextColor() const { return _textColor; } 
    private:
        Rectangle _rect;
        std::function<void()> _onClick;

        float _textPadding = 20.0f;
        float _cornerRadius = 0.6f;
        
        Color _bgColor = {255, 255, 255, 33};         // white, semi-transparent
        Color _hoverColor = {255, 255, 255, 150};      // white, more opaque on hover
        Color _pressedColor = {200, 200, 200, 180};    // slightly gray, pressed
        Color _textColor = {255, 255, 255, 255};          // white

        bool _isHovered = false;
        bool _wasPressed = false;

        Label _label;
    };
}
#endif