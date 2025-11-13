#include "Button.h"

#include <utility> 

namespace app::ui {
    Button::Button(float x, float y, float width, float height, const std::string& text, std::function<void()> onClick)
        : _rect{ x, y, width, height }, _text(text), _onClick(onClick) {}


    void Button::update() {
        Vector2 mouse = GetMousePosition();
        _isHovered = CheckCollisionPointRec(mouse, _rect);


        if (_isHovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            _wasPressed = true;
        }

        if (_wasPressed && IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
            if (_isHovered && _onClick) {
                _onClick();
            }
            _wasPressed = false;
        }

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) == false) {
            _wasPressed = false;
        }
    }

    void Button::render() const {
        Color bg = _wasPressed ? _pressedColor : (_isHovered ? _hoverColor : _bgColor);

        // the 20 here is the number of segments for rounded corners, the higher the smoother
        DrawRectangleRounded(_rect, _cornerRadius / (_rect.width < _rect.height ? _rect.width : _rect.height), 20, bg);
        
        Vector2 textSize = MeasureTextEx(GetFontDefault(), _text.c_str(), static_cast<float>(_fontSize), 1.0f);

        // here we need to calculate the text position!
        
        float tx;
        switch (_textAlignment) {
            case TextAlignment::LEFT:
                tx = _rect.x + _padding;
                break;
            case TextAlignment::CENTER: 
                tx = _rect.x + (_rect.width - textSize.x) / 2.0f;
                break;
            case TextAlignment::RIGHT:
                tx = _rect.x + _rect.width - textSize.x - _padding;
                break;
        }

        float ty = _rect.y + (_rect.height - textSize.y) / 2.0f;

        DrawTextEx(GetFontDefault(), _text.c_str(), { tx, ty }, static_cast<float>(_fontSize), 1.0f, _textColor);
    }




    // TEMPORARY for mainMenuState to be implemented (maybe will keep idk)
    void Button::setText(const std::string& text) { // allows outside code to alter button text
        _text = text;
    }

    void Button::setPosition(float x, float y) { // allows outside code to move button rectangle to new (x, y) pos
        _rect.x = x;
        _rect.y = y;
    }

    void Button::setSize(float width, float height) { // allows outside code to adjust button size
        _rect.width = width;
        _rect.height = height;
    }

    void Button::setOnClick(std::function<void()> onClick) { // allows outside code to run a callback when button clicked
        _onClick = std::move(onClick);
    }
}