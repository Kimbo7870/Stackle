/*
 * Button.cpp
 *
 *  Author: Jan Schweikert
 *
 *      Implementation of button UI component.
 */

#include "Button.h"
#include "app/audio/Sound.h"

namespace app::ui {
    Button::Button(float x, float y, float width, float height, const std::string& text, int fontSize, std::function<void()> onClick)
        : _rect{ x, y, width, height }, 
          _onClick(onClick),
          _label({ x + width / 2.0f, y + height / 2.0f }, text, fontSize, _textColor, TextAlignment::CENTER)
    { }


    void Button::update() {
        Vector2 mouse = GetMousePosition();
        _isHovered = CheckCollisionPointRec(mouse, _rect);


        if (_isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            _wasPressed = true;
        }

        if (_wasPressed && IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            if (_isHovered && _onClick) {
                playSound("src/resources/music/ui-pop-sound-316482.mp3");
                _onClick();
            }
            _wasPressed = false;
        }

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) == false) {
            _wasPressed = false;
        }
    }

    void Button::render(const Font& font) const {
        Color bg = _wasPressed ? _pressedColor : (_isHovered ? _hoverColor : _bgColor);
        DrawRectangleRounded(_rect, _cornerRadius, 20, bg);
        _label.render(font);
    }

    void Button::setTextAlignment(TextAlignment alignment) {
        _label.setTextAlignment(alignment);

        Vector2 newPosition;
        newPosition.y = _rect.y + _rect.height / 2.0f;

        switch (alignment) {
            case TextAlignment::LEFT:
                newPosition.x = _rect.x + _textPadding;
                break;
            case TextAlignment::CENTER:
                newPosition.x = _rect.x + _rect.width / 2.0f;
                break;
            case TextAlignment::RIGHT:
                newPosition.x = _rect.x + _rect.width - _textPadding;
                break;
        }
        _label.setPosition(newPosition);
    }
}